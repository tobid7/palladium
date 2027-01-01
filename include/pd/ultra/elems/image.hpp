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
class PD_API Image : public ElementBase {
 public:
  Image() {}
  Image(PD::Li::Texture* tex, const PD::fvec2& pos, float rounding = 0.f,
        UltraAlignment align = 0)
      : pColor(0xffffffff), pRounding(rounding) {
    this->pAlignment = align;
    this->pPos = pos;
    SetTexture(tex);
  }
  Image(PD::Li::Texture* tex, float x, float y, float rounding = 0.f,
        UltraAlignment align = 0)
      : pColor(0xffffffff), pRounding(rounding) {
    this->pAlignment = align;
    this->pPos = PD::fvec2(x, y);
    SetTexture(tex);
  }
  ~Image() {}

  void Draw(PD::Li::Drawlist& l) override;

  void SetColor(const PD::Color& color) { pColor = color; }
  void SetRounding(float r) { pRounding = r; }
  void SetTexture(PD::Li::Texture* tex) {
    pTex = tex;
    SetSize(pTex->GetSize());
  }

 private:
  PD::Color pColor = 0xffffffff;
  PD::Li::Texture* pTex = nullptr;
  float pRounding = 0.f;
};
}  // namespace Ultra

}  // namespace PD