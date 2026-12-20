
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

#include <pd/ui7/container/progressbar.hpp>

namespace PD {
namespace UI7 {
PD_API void ProgressBar::Draw() {
  const fvec2 pos = FinalPos();
  const fvec2 size = GetSize();
  list->PathRect(pos, pos + size, io->FrameRounding);
  list->PathFill(io->Theme.Get(UI7Color_FrameBackground));
  list->PathRect(pos + 2.f, pos + size - 2.f, io->FrameRounding);
  list->PathFill(io->Theme.Get(UI7Color_FrameBackgroundHovered));
  if (pValue == pValue) {
    const float v = std::clamp(pValue, 0.f, 1.f);
    if (v > 0.f) {
      list->PathRect(pos + 2.f,
                     pos + fvec2(2.f + (size.x - 4.f) * v, size.y - 2.f),
                     io->FrameRounding);
      list->PathFill(io->Theme.Get(UI7Color_Progressbar));
    }
  }
  if (io->ShowFrameBorder) {
    list->PathRect(pos + 0.5f, pos + size - 0.5f, io->FrameRounding);
    list->PathStroke(io->Theme.Get(UI7Color_Border), 1,
                     LiDrawFlags_Close | LiDrawFlags_AA);
  }
  if (!pLabel.empty()) {
    list->SetFont(GetFont());
    list->DrawTextEx(pos, pLabel.c_str(), io->Theme.Get(UI7Color_Text),
                     LiTextFlags_AlignMid, size);
  }
}
}  // namespace UI7
}  // namespace PD
