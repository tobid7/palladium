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

#include <pd/ui7/container/inputtext.hpp>

namespace PD {
namespace UI7 {
PD_API void InputText::pActivate() {
  auto& ih = io->InputHandler;
  ih.ActiveText = id;
  ih.ActiveTextSeen = true;
  cursor = text->size();
  osk = false;
  const bool pw = flags & UI7InputTextFlags_Password;
  const PDHidBackendFlags hf = Hid::GetFlags();
  if (io->TextInputMode == UI7TextInputMode_System &&
      (hf & PDHidBackendFlags_HasSystemKeyboard)) {
    if (Hid::SystemKeyboard(*text, hint, pw)) changed = true;
    ih.ActiveText = 0;
    return;
  }
  if (io->TextInputMode == UI7TextInputMode_Auto &&
      (hf & PDHidBackendFlags_HasTextInput)) {
    Hid::StartTextInput();
    return;
  }
  osk = true;
  Keyboard::Type t = Keyboard::Default;
  if (flags & UI7InputTextFlags_Numeric) {
    t = Keyboard::Numpad;
  } else if (pw) {
    t = Keyboard::Password;
  }
  io->Keyboard.Open(text, hint, t, id);
}

PD_API void InputText::pDeactivate() {
  auto& ih = io->InputHandler;
  if (ih.ActiveText != id) return;
  ih.ActiveText = 0;
  if (!osk) Hid::StopTextInput();
}

PD_API bool InputText::pRepeat(const Hid::Keyboard::Key& k) {
  u64 now = PD::Os::GetTime();
  if (Hid::IsEvent(Hid::Event::Down, k)) {
    repeat_key = k;
    repeat_time = now + 400;
    return true;
  }
  if (repeat_key == k && Hid::IsEvent(Hid::Event::Held, k) &&
      now >= repeat_time) {
    repeat_time = now + 35;
    return true;
  }
  return false;
}

PD_API void InputText::HandleInput() {
  if (inp_done) {
    return;
  }
  auto& ih = io->InputHandler;
  color = UI7Color_FrameBackground;
  fvec4 r(FinalPos(), fvec2(width, size.y));
  if (ih.DragObject(this->GetID(), r)) {
    if (ih.DragReleased && ih.ActiveText != id) {
      pActivate();
    }
  }
  if (ih.IsHeld(this->GetID())) {
    color = UI7Color_FrameBackgroundActive;
  } else if (ih.IsHovered(this->GetID(), r)) {
    color = UI7Color_FrameBackgroundHovered;
  }
  if (ih.ActiveText == id) {
    ih.ActiveTextSeen = true;
    if (osk) {
      io->Keyboard.SetTarget(text);
      if (io->Keyboard.ConsumeEdited()) changed = true;
      cursor = text->size();
    } else {
      using K = Hid::Keyboard;
      const bool click = Hid::IsEvent(Hid::Event::Down, Hid::Gamepad::Touch) ||
                         Hid::IsEvent(Hid::Event::Down, K::MouseLeft);
      if ((click && !Li::Math::InBounds(Hid::MousePos(), r)) ||
          Hid::IsEvent(Hid::Event::Down, K::Enter) ||
          Hid::IsEvent(Hid::Event::Down, K::Escape)) {
        pDeactivate();
      } else {
        cursor = std::min(cursor, text->size());
        const std::string& in = Hid::GetTextInput();
        if (!in.empty()) {
          if (flags & UI7InputTextFlags_Numeric) {
            for (char c : in) {
              if ((c >= '0' && c <= '9') || c == '.' || c == ',' || c == '-' ||
                  c == '+') {
                text->insert(cursor++, 1, c);
                changed = true;
              }
            }
          } else {
            text->insert(cursor, in);
            cursor += in.size();
            changed = true;
          }
        }
        if (pRepeat(K::Backspace) && cursor > 0) {
          size_t p = Strings::U8Prev(*text, cursor);
          text->erase(p, cursor - p);
          cursor = p;
          changed = true;
        }
        if (pRepeat(K::Delete) && cursor < text->size()) {
          text->erase(cursor, Strings::U8Next(*text, cursor) - cursor);
          changed = true;
        }
        if (pRepeat(K::Left)) cursor = Strings::U8Prev(*text, cursor);
        if (pRepeat(K::Right)) cursor = Strings::U8Next(*text, cursor);
        if (Hid::IsEvent(Hid::Event::Down, K::Home)) cursor = 0;
        if (Hid::IsEvent(Hid::Event::Down, K::End)) cursor = text->size();
      }
    }
  }
  inp_done = true;
}

PD_API void InputText::Draw() {
  const bool active = io->InputHandler.ActiveText == id;
  const fvec2 p = FinalPos();
  const fvec2 fs(width, size.y);
  list->SetFont(GetFont());
  list->PathRect(p, p + fs, io->FrameRounding);
  list->PathFill(
      io->Theme.Get(active ? UI7Color_FrameBackgroundActive : color));
  if (active) {
    list->DrawRect(p, fs, io->Theme.Get(UI7Color_Selector), 1);
  } else if (io->ShowFrameBorder) {
    list->PathRect(p + 0.5f, p + fs - 0.5f, io->FrameRounding);
    list->PathStroke(io->Theme.Get(UI7Color_Border), 1,
                     LiDrawFlags_Close | LiDrawFlags_AA);
  }
  const float pad = io->FramePadding.x * 0.5f;
  list->PushClipRect(fvec4(p.x + pad, p.y, width - pad * 2, size.y));
  fvec2 tp = p + fvec2(pad, io->FramePadding.y * 0.5f);
  list->LayerUp();
  if (text->empty()) {
    if (!active && !hint.empty()) {
      list->DrawText(tp, hint.c_str(), io->Theme.Get(UI7Color_TextDead));
    }
    if (active && (PD::Os::GetTime() / 500) % 2 == 0) {
      list->DrawRectFilled(tp, fvec2(1, io->ItemRowHeight),
                           io->Theme.Get(UI7Color_Text));
    }
  } else {
    const bool pw = flags & UI7InputTextFlags_Password;
    std::string mask;
    if (pw) mask = std::string(Strings::U8Count(*text), '*');
    const std::string& disp = pw ? mask : *text;
    float off = 0.f;
    float cx = 0.f;
    if (active) {
      size_t cb = pw ? Strings::U8Count(*text, cursor) : cursor;
      cx = io->Font->GetTextBounds(disp.substr(0, cb).c_str(), io->FontScale).x;
      off = std::max(0.f, cx - (width - pad * 3));
    }
    list->DrawText(tp - fvec2(off, 0), disp.c_str(),
                   io->Theme.Get(UI7Color_Text));
    if (active && (PD::Os::GetTime() / 500) % 2 == 0) {
      list->DrawRectFilled(tp + fvec2(cx - off, 0), fvec2(1, io->ItemRowHeight),
                           io->Theme.Get(UI7Color_Text));
    }
  }
  list->LayerDown();
  list->PopClipRect();
  list->DrawText(p + fvec2(width + io->ItemSpace.x, io->FramePadding.y * 0.5f),
                 label.c_str(), io->Theme.Get(UI7Color_Text));
}

PD_API void InputText::Update() {
  tdim = tdim1 * io->FontScale;
  this->SetSize(fvec2(width + io->ItemSpace.x + tdim.x,
                      io->ItemRowHeight + io->FramePadding.y));
}
}  // namespace UI7
}  // namespace PD
