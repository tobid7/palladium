#pragma once

/*
MIT License
Copyright (c) 2024 - 2026 René Amthor (tobid7)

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

#include <pd/ui7/container/container.hpp>

namespace PD {
namespace UI7 {
/**
 * Progressbar
 */
class PD_API ProgressBar : public Container {
 public:
  ProgressBar() {}
  ~ProgressBar() = default;

  /**
   * Setup the bar in place
   * @param value Progress [0.0 - 1.0]
   * @param label Text drawn centered on the bar
   * @param size Size of the bar
   */
  void Set(float value, std::string_view label, const fvec2& size) {
    pValue = value;
    pLabel.assign(label);
    SetSize(size);
  }

  void Draw() override;

  void Reset() override {
    Container::Reset();
    pValue = 0.f;
    pLabel.clear();
  }

 private:
  float pValue = 0.f;
  std::string pLabel;
};
}  // namespace UI7
}  // namespace PD
