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

#include <pd/ui7/container/selectable.hpp>

namespace PD {
namespace UI7 {
PD_API void Selectable::HandleInput() {
  /// Ensure to only check input once
  if (inp_done) {
    return;
  }
  fvec4 r(FinalPos(), size);
  pressed = io->InputHandler.DragObject(this->GetID(), r) &&
            io->InputHandler.DragReleased;
  held = io->InputHandler.IsHeld(this->GetID());
  if (held) {
    io->InputHandler.ScrollableObject = this->GetID();
  }
  hovered = io->InputHandler.IsHovered(this->GetID(), r);
  inp_done = true;
}

PD_API void Selectable::Draw() {
  const fvec2 p = FinalPos();
  if (selected || hovered || held) {
    UI7Color color = UI7Color_FrameBackground;
    if (held) {
      color = UI7Color_FrameBackgroundActive;
    } else if (hovered) {
      color = UI7Color_FrameBackgroundHovered;
    }
    list->PathRect(p, p + size, io->FrameRounding);
    list->PathFill(io->Theme.Get(color));
  }
  list->SetFont(GetFont());
  list->LayerUp();
  list->DrawText(p + io->FramePadding * 0.5f, label.c_str(),
                 io->Theme.Get(UI7Color_Text));
  list->LayerDown();
}

PD_API void Selectable::Update() {
  tdim = tdim1 * io->FontScale;
  this->SetSize(fvec2(width, tdim.y + io->FramePadding.y));
}
}  // namespace UI7
}  // namespace PD
