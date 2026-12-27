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
#include <pd/ui7/io.hpp>

namespace PD {
namespace UI7 {
/**
 * Tab Bar (row of tabs)
 */
class PD_API TabBar : public Container {
 public:
  TabBar() = default;
  ~TabBar() = default;

  /**
   * Start a new list of tabs
   * @param selected ID of the selected tab (0 selects the first one)
   * @param width Width of the row
   */
  void Begin(u32* selected, float width);
  /** Add a tab, returns true if it is selected */
  bool Add(const std::string& label);
  void Fit();
  float TabsWidth(bool shrunk) const;

  void HandleInput() override;
  void Draw() override;
  void Update() override;

 private:
  struct Tab {
    u32 id;
    std::string label;
    float text;   ///< Text width
    float width;  ///< Tab width
  };
  std::vector<Tab> tabs;
  u32* selected = nullptr;
  u32 hovered = 0;
  float width = 0.f;
};
}  // namespace UI7
}  // namespace PD
