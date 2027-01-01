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

#include <pd/ui7/container/combo.hpp>

namespace PD {
namespace UI7 {
PD_API void Combo::HandleInput() {
  /// Ensure to only check input once
  if (inp_done) {
    return;
  }
  color = UI7Color_FrameBackground;
  fvec4 r(FinalPos(), fvec2(width, size.y));
  if (io->InputHandler.DragObject(this->GetID(), r) &&
      io->InputHandler.DragReleased) {
    open_req = true;
  }
  if (io->InputHandler.IsHeld(this->GetID())) {
    color = UI7Color_FrameBackgroundActive;
  } else if (io->InputHandler.IsHovered(this->GetID(), r)) {
    color = UI7Color_FrameBackgroundHovered;
  }
  inp_done = true;
}

PD_API void Combo::Draw() {
  const fvec2 p = FinalPos();
  const fvec2 fs(width, size.y);
  const fvec2 pad = io->FramePadding * 0.5f;
  list->SetFont(GetFont());
  list->PathRect(p, p + fs, io->FrameRounding);
  list->PathFill(io->Theme.Get(color));
  if (io->ShowFrameBorder) {
    list->PathRect(p + 0.5f, p + fs - 0.5f, io->FrameRounding);
    list->PathStroke(io->Theme.Get(UI7Color_Border), 1,
                     LiDrawFlags_Close | LiDrawFlags_AA);
  }

  const fvec2 as(io->ItemRowHeight * 0.5f, io->ItemRowHeight * 0.25f);
  const fvec2 ap =
      p + fvec2(fs.x - as.x - io->FramePadding.x, (fs.y - as.y) * 0.5f);
  list->LayerUp();
  list->DrawTriangleFilled(ap, ap + fvec2(as.x, 0),
                           ap + fvec2(as.x * 0.5f, as.y),
                           io->Theme.Get(UI7Color_Text), LiDrawFlags_AA);

  list->PushClipRect(
      fvec4(p.x + pad.x, p.y, std::max(0.f, ap.x - p.x - pad.x * 2), fs.y));
  list->DrawText(p + pad, preview.c_str(), io->Theme.Get(UI7Color_Text));
  list->PopClipRect();
  list->LayerDown();
  list->DrawText(p + fvec2(width + io->ItemSpace.x, pad.y), label.c_str(),
                 io->Theme.Get(UI7Color_Text));
}

PD_API void Combo::Update() {
  tdim = tdim1 * io->FontScale;
  this->SetSize(fvec2(width + io->ItemSpace.x + tdim.x,
                      io->ItemRowHeight + io->FramePadding.y));
}
}  // namespace UI7
}  // namespace PD
