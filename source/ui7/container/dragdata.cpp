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

#include <pd/ui7/container/dragdata.hpp>
#include <pd/ui7/container/label.hpp>

namespace PD {
namespace UI7 {
// Setup Supported Datatypes (Probably making this Object
// header only to not care about datatype support)
template class PD_API DragData<float>;
template class PD_API DragData<int>;
template class PD_API DragData<double>;
template class PD_API DragData<u8>;
template class PD_API DragData<u16>;
template class PD_API DragData<u32>;
template class PD_API DragData<u64>;
template <typename T>
PD_API void DragData<T>::HandleInput() {
  /// Ensure to only check input once
  if (inp_done) {
    return;
  }
  // Assert(screen.get(), "Screen is not set up!");
  // if (screen->ScreenType() == Screen::Bottom) {
  float off_x = 0;
  for (size_t i = 0; i < elm_count; i++) {
    std::string p;
    if constexpr (std::is_floating_point_v<T>) {
      p = std::format("{:.{}f}", data[i], precision);
    } else {
      p = std::format("{}", data[i]);
    }
    vec2 tdim = io->Font->GetTextBounds(p.c_str(), io->FontScale);
    // Unsafe but is the fastest solution
    if (io->InputHandler.DragObject(
            this->GetID() + i + 1,
            fvec4(FinalPos() + fvec2(off_x, 0), tdim + io->FramePadding))) {
      const double v =
          data[i] + double(step) * (io->InputHandler.DragPosition.x -
                                    io->InputHandler.DragLastPosition.x);
      if (v <= double(this->min)) {
        data[i] = this->min;
      } else if (v >= double(this->max)) {
        data[i] = this->max;
      } else {
        data[i] = T(v);
      }
    }
    off_x += tdim.x + io->ItemSpace.x + io->FramePadding.x;
  }
  //}
  inp_done = true;
}

template <typename T>
PD_API void DragData<T>::Draw() {
  // Assert(io.get() && list.get(), "Did you run Container::Init correctly?");
  // io->Ren->OnScreen(screen);
  float off_x = 0.f;
  for (size_t i = 0; i < elm_count; i++) {
    std::string p;
    if constexpr (std::is_floating_point_v<T>) {
      p = std::format("{:.{}f}", data[i], precision);
    } else {
      p = std::format("{}", data[i]);
    }
    vec2 td = io->Font->GetTextBounds(p.c_str(), io->FontScale);
    u32 eid = this->GetID() + i + 1;
    UI7Color c = UI7Color_Button;
    if (io->InputHandler.IsHeld(eid)) {
      c = UI7Color_ButtonActive;
    } else if (io->InputHandler.IsHovered(eid,
                                          fvec4(FinalPos() + fvec2(off_x, 0),
                                                td + io->FramePadding))) {
      c = UI7Color_ButtonHovered;
    }
    list->PathRect(FinalPos() + fvec2(off_x, 0),
                   FinalPos() + fvec2(off_x, 0) + td + io->FramePadding,
                   io->FrameRounding);
    list->PathFill(io->Theme.Get(c));
    if (io->ShowFrameBorder) {
      const fvec2 bp = FinalPos() + fvec2(off_x, 0);
      list->PathRect(bp + 0.5f, bp + td + io->FramePadding - 0.5f,
                     io->FrameRounding);
      list->PathStroke(io->Theme.Get(UI7Color_Border), 1,
                       LiDrawFlags_Close | LiDrawFlags_AA);
    }
    list->LayerUp();
    list->DrawTextEx(FinalPos() + fvec2(off_x, 0), p.c_str(),
                     io->Theme.Get(UI7Color_Text), LiTextFlags_AlignMid,
                     td + io->FramePadding);
    list->LayerDown();
    off_x += td.x + io->ItemSpace.x + io->FramePadding.x;
  }
  list->DrawText(FinalPos() + fvec2(off_x, io->FramePadding.y * 0.5),
                 label.c_str(), io->Theme.Get(UI7Color_Text));
}

template <typename T>
PD_API void DragData<T>::Update() {
  // Assert(io.get(), "Did you run Container::Init correctly?");
  //  Probably need to find a faster solution (caching sizes calculated here)
  list->SetFont(GetFont());
  tdim = tdim1 * io->FontScale;
  float off_x = 0;
  for (size_t i = 0; i < elm_count; i++) {
    std::string p;
    if constexpr (std::is_floating_point_v<T>) {
      p = std::format("{:.{}f}", data[i], precision);
    } else {
      p = std::format("{}", data[i]);
    }
    vec2 tdim = io->Font->GetTextBounds(p.c_str(), io->FontScale);
    off_x += tdim.x + io->ItemSpace.x + io->FramePadding.x;
  }
  this->SetSize(vec2(tdim.x + off_x, tdim.y + io->FramePadding.y));
}
}  // namespace UI7
}  // namespace PD