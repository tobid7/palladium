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
 * Selectable Object (clickable row)
 */
class PD_API Selectable : public Container {
 public:
  Selectable(const std::string& label, UI7::IO& io) {
    this->label = label;
    this->tdim1 = io.Font->GetTextBounds(label.c_str(), 1.f);
  }
  ~Selectable() = default;

  /**
   * Setup/Update
   * @param selected Draw the row as selected
   * @param width Width of the row
   */
  void Set(bool selected, float width) {
    this->selected = selected;
    this->width = width;
  }

  float MinWidth(const UI7::IO& io) const {
    return tdim1.x * io.FontScale + io.FramePadding.x;
  }

  /** Only return true for 1 time */
  bool IsPressed() {
    bool r = pressed;
    pressed = false;
    return r;
  }

  void HandleInput() override;
  void Draw() override;
  void Update() override;

 private:
  fvec2 tdim1;            ///< Label size at FontScale 1
  fvec2 tdim;             ///< Text size
  float width = 0.f;      ///< Row width
  std::string label;      ///< Label of the row
  bool selected = false;  ///< Draw as selected
  bool hovered = false;   ///< Mouse is over the row
  bool held = false;      ///< Row is held down
  bool pressed = false;   ///< Was pressed (last frame)
};
}  // namespace UI7
}  // namespace PD
