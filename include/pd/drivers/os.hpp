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

#include <pd/drivers/interface.hpp>

namespace PD {
class PD_API OsDriver : public DriverInterface {
 public:
  OsDriver(std::string_view name = "Default") : DriverInterface(name) {}
  virtual ~OsDriver() {}

  virtual u64 GetTime() const;
  virtual u64 GetTimeNano() const;
};

class PD_API Os {
 public:
  Os() = default;
  ~Os() = default;

  template <typename T, typename... Args>
  static void UseDriver(Args&&... args) {
    // assert(driver == nullptr && "OS Driver already set");
    driver = std::make_unique<T>(std::forward<Args>(args)...);
  }

  static u64 GetTime() { return driver->GetTime(); }
  static u64 GetTimeNano() { return driver->GetTimeNano(); }

  static const char* GetDriverName() { return driver->GetName(); }

 private:
  static std::unique_ptr<OsDriver> driver;
};
}  // namespace PD