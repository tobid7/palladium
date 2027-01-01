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

#include <pd/ui7/container/container.hpp>
#include <pd/ui7/io.hpp>

namespace PD {
namespace UI7 {
/**
 * Combo (Dropdown menu)
 */
class PD_API Combo : public Container {
 public:
  Combo(const std::string& label, UI7::IO& io) {
    this->label = label;
    this->tdim1 = io.Font->GetTextBounds(label.c_str(), 1.f);
  }
  ~Combo() = default;

  void SetFrameWidth(float v) { width = v; }
  float LabelWidth(const UI7::IO& io) const {
    return tdim1.x * io.FontScale + io.ItemSpace.x;
  }

  void HandleInput() override;
  void Draw() override;
  void Update() override;

  void SetPreview(std::string_view v) { preview.assign(v); }
  float FrameWidth() const { return width; }

  bool OpenRequest() {
    bool r = open_req;
    open_req = false;
    return r;
  }

 private:
  fvec2 tdim1;        ///< Label size at FontScale 1
  fvec2 tdim;         ///< Label size
  float width = 0.f;  ///< Frame width
  UI7Color color = UI7Color_FrameBackground;
  std::string label;
  std::string preview;
  bool open_req = false;
};
}  // namespace UI7
}  // namespace PD
