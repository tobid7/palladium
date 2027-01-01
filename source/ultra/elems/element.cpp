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

#include <pd/drivers/drivers.hpp>
#include <pd/ultra/container.hpp>
#include <pd/ultra/elems/element.hpp>

namespace PD {
namespace Ultra {
PD_API bool ElementBase::RevisionUpdate(PD::u32 req) {
  if (req != pCanvasRev) {
    pCanvasRev = req;
    return true;
  } else {
    return false;
  }
}
PD_API void ElementBase::Update() {
  if (!pParent)
    pRenderspace = PD::fvec4(pPos, pPos + pSize);
  else
    pRenderspace = pParent->GetCanvas().VTranslateObject(
        pParent->GetTopLeft() + pPos, pSize, pAlignment);
  UpdateInput();
  /*pRenderspace = PD::fvec4(pParent->GetTopLeft() + pPos,
                           pParent->GetTopLeft() + pPos + pSize);*/
}

PD_API void ElementBase::UpdateInput() {
  if (PD::Li::Math::InSpace(
          PD::Hid::MousePos(),
          PD::fvec4(pRenderspace.TopLeft(), pRenderspace.BotRight()))) {
    if (pHover && !pFocued) {
      pHover();
      pFocued = true;
    }
    if (PD::Hid::IsEvent(PD::Hid::Event::Up, PD::Hid::Gamepad::Touch)) {
      if (pPress) {
        pPress();
      }
    }
  } else {
    if (pUnHover && pFocued) {
      pUnHover();
      pFocued = false;
    }
  }
}
}  // namespace Ultra
}  // namespace PD