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

#include <pd/ultra/container.hpp>
#include <pd/ultra/elems/text.hpp>

namespace PD {
namespace Ultra {
PD_API void Text::Draw(PD::Li::Drawlist& l) {
  if (!pFont) return;
  l.SetFont(pFont);
  l.SetFontscale(pParent->GetCanvas().VTranslateFontscale(pFontScale));
  l.DrawText(pRenderspace.TopLeft(), pText.c_str(), pColor);
}

PD_API void Text::Update() {
  if (!pFont) return;
  if (!pParent) ElementBase::Update();
  pRenderspace = pParent->GetCanvas().VTranslateObject(
      pParent->GetTopLeft() + pPos,
      pFont->GetTextBounds(
          pText.c_str(), pParent->GetCanvas().VTranslateFontscale(pFontScale)),
      pAlignment, true);
}
}  // namespace Ultra
}  // namespace PD