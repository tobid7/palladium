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

#include <pd/core/core.hpp>
#include <pd/ultra/elems/element.hpp>

namespace PD {
namespace Ultra {
class PD_API Button : public ElementBase {
 public:
  Button() {}
  Button(const PD::fvec2& pos, const PD::fvec2& size, const PD::Color& color,
         float rounding = 0.f, UltraAlignment align = 0)
      : pColor(color), pRounding(rounding) {
    this->pAlignment = align;
    this->pPos = pos;
    this->pSize = size;
  }
  Button(float x, float y, float w, float h, const PD::Color& color,
         float rounding = 0.f, UltraAlignment align = 0)
      : pColor(color), pRounding(rounding) {
    this->pAlignment = align;
    this->pPos = PD::fvec2(x, y);
    this->pSize = PD::fvec2(w, h);
  }
  ~Button() {}

  void Draw(PD::Li::Drawlist& l) override;
  void Update() override;
  void SetColor(const PD::Color& color) { pColor = color; }
  void SetFocusedColor(const PD::Color& color) { pHovered = color; }
  void SetTextColor(const PD::Color& color) { pTextColor = color; }
  void SetRounding(float r) { pRounding = r; }
  void SetLined(bool v) { pLined = v; }
  void SetThickness(int v) { pThickness = v; }
  void SetText(const std::string& text) { pText = text; }
  void SetAutoSizePadding(const PD::fvec2& size) { pAsp = size; }

  // Discard these funcs
  void OnFocus(EventFunc func) override {}
  void OnUnFocus(EventFunc func) override {}

 private:
  std::string pText;
  PD::Color pRenderColor;
  PD::Color pColor;
  PD::Color pHovered;
  PD::Color pTextColor;
  float pRounding = 0.f;
  bool pLined = false;
  int pThickness = 1.f;
  // Auto-Size-Padding
  PD::fvec2 pAsp = PD::fvec2(30, 10);
};
}  // namespace Ultra

}  // namespace PD