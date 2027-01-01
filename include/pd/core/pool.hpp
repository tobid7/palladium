#pragma once

/*
MIT License
Copyright (c) 2024 - 2027 René Amthor (tobid7)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
 */

#include <pd/common.hpp>
namespace PD {
// lets take use of c++ 20 concepts
// https://en.cppreference.com/w/cpp/language/constraints.html
template <typename T>
concept Resettable = requires(T& v) { v.Reset(); };

template <typename T, typename Alloc = std::allocator<T>>
class Pool {
 public:
  using value_type = T;
  using iterator = T*;
  using const_iterator = const T*;

  Pool() = default;
  ~Pool() {
    FreeLate();
    if (pData) {
      for (size_t i = 0; i < pCap; i++) {
        std::allocator_traits<Alloc>::destroy(pAlloc, &pData[i]);
      }
      pAlloc.deallocate(pData, pCap);
      pData = nullptr;
    }
  }

  static Pool* Create(size_t size) { return new Pool(size); }

  void Init(size_t size) {
    if (pData) {
      for (size_t i = 0; i < pCap; i++) {
        std::allocator_traits<Alloc>::destroy(pAlloc, &pData[i]);
      }
      if (pLateFree) {
        pLate.push_back({pData, pCap});
      } else {
        pAlloc.deallocate(pData, pCap);
      }
    }
    pPos = 0;
    pCap = size;
    pData = pAlloc.allocate(size);
    for (size_t i = 0; i < pCap; i++) {
      std::allocator_traits<Alloc>::construct(pAlloc, &pData[i]);
    }
    PDLOG("Pool::Init({})", size);
  }

  Pool(const Pool&) = delete;
  Pool(Pool&&) = delete;
  Pool& operator=(const Pool&) = delete;
  Pool& operator=(Pool&&) = delete;

  T* Allocate(size_t num = 1) {
    ExpandIf(num);
    T* ret = &pData[pPos];
    pPos += num;
    return ret;
  }

  void Push(const T& elem) {
    T* e = Allocate(1);
    *e = elem;
  }

  void Put(size_t idx, const T& elem) {
    if (idx >= pCap) ExpandIf(idx + 1 - pPos);
    pData[idx] = elem;
  }

  void ExpandIf(size_t req) {
    if ((pPos + req) <= pCap) return;
    size_t ncap = std::max(pCap * 2, pPos + req);
    T* nu = pAlloc.allocate(ncap);
    if (pData) {
      for (size_t i = 0; i < pPos; i++) {
        std::allocator_traits<Alloc>::construct(
            pAlloc, &nu[i], std::move_if_noexcept(pData[i]));
      }
      for (size_t i = 0; i < pCap; i++) {
        std::allocator_traits<Alloc>::destroy(pAlloc, &pData[i]);
      }
      if (pLateFree) {
        pLate.push_back({pData, pCap});
      } else {
        pAlloc.deallocate(pData, pCap);
      }
    }
    for (size_t i = pPos; i < ncap; i++) {
      std::allocator_traits<Alloc>::construct(pAlloc, &nu[i]);
    }
    PDLOG("Pool::ExpandIf({}): {} -> {}", req, pCap, ncap);
    pData = nu;
    pCap = ncap;
  }

  void Reset() {
    for (size_t i = 0; i < pCap; i++) {
      std::allocator_traits<Alloc>::destroy(pAlloc, &pData[i]);
    }
    pPos = 0;
    for (size_t i = 0; i < pCap; i++) {
      std::allocator_traits<Alloc>::construct(pAlloc, &pData[i]);
    }
  }

  void ResetFast() {
    if constexpr (Resettable<T>) {
      for (size_t i = 0; i < pPos; i++) {
        pData[i].Reset();
      }
    } else if constexpr (!std::is_trivially_destructible_v<T>) {
      PDWARN(
          "ResetFast should only be executed with a non destructible type or a "
          "class/struct that has a Reset func! {} is not "
          "trivially_destructible and has no reset func.",
          TypeName<T>());
    }
    pPos = 0;
  }

  void SetLateFree(bool v) { pLateFree = v; }

  void FreeLate() {
    for (auto& [ptr, cap] : pLate) pAlloc.deallocate(ptr, cap);
    pLate.clear();
  }

  /** THE ILLEGAL RESET FUNC */
  void NoReset() { pPos = 0; }

  /**
   * Copy the data of another pool
   */
  void AppendCopy(const Pool& v) {
    if (!v.size()) return;
    ExpandIf(v.size());
    for (size_t i = 0; i < v.size(); i++) {
      pData[pPos + i] = v.pData[i];
    }
    pPos += v.size();
  }

  /**
   * Move the data of another pool
   */
  void AppendMove(Pool& v) {
    if (!v.size()) return;
    ExpandIf(v.size());
    for (size_t i = 0; i < v.size(); i++) {
      pData[pPos + i] = std::move(v.pData[i]);
    }
    pPos += v.size();
    v.ResetFast();
  }

  size_t size() const { return pPos; }
  size_t capacity() const { return pCap; }
  T& at(size_t idx) { return pData[idx]; }
  const T& at(size_t idx) const { return pData[idx]; }
  iterator begin() { return pData; }
  iterator end() { return pData + pPos; }
  const_iterator begin() const { return pData; }
  const_iterator end() const { return pData + pPos; }

  T& operator[](size_t idx) { return at(idx); }
  const T& operator[](size_t idx) const { return at(idx); }

 private:
  Pool(size_t size) : pCap(size), pPos(0) {
    pPos = 0;
    pCap = size;
    pData = pAlloc.allocate(size);
    for (size_t i = 0; i < pCap; i++) {
      std::allocator_traits<Alloc>::construct(pAlloc, &pData[i]);
    }
    PDLOG("Pool::Init({})", size);
  }

  size_t pCap = 0;
  size_t pPos = 0;
  Alloc pAlloc;
  T* pData = nullptr;
  bool pLateFree = false;
  std::vector<std::pair<T*, size_t>> pLate;
};
}  // namespace PD