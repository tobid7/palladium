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

#include <pd/core/fnv.hpp>
#include <pd/core/strings.hpp>

namespace PD {
template <typename T>
class HashID {
 public:
  using __Type = T;

  constexpr HashID() {};
  constexpr HashID(T id) { pID = id; }
  HashID(const std::string& name) {
    pID = Detail::FNV1A<T>::Hash(name);
#ifdef PD_HASHID_KEEP_STR
    pName = name;
#endif
  }
  constexpr HashID(const char* name) {
    pID = Detail::FNV1A<T>::Hash(std::string_view(name));
#ifdef PD_HASHID_KEEP_STR
    pName = name;
#endif
  }
  ~HashID() {}

  constexpr T Get() { return pID; }

  std::string GetName() const {
#ifdef PD_HASHID_KEEP_STR
    return pName;
#else
    return std::format("hash({:#08x})", pID);
#endif
  }

  operator T() const { return pID; }
  // operator std::string() const { return GetName(); }

 private:
  T pID;
#ifdef PD_HASHID_KEEP_STR
  str pName;
#endif
};

using HashID32 = HashID<u32>;
using HashID64 = HashID<u64>;
}  // namespace PD