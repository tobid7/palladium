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

#include <pd/ui7/container/tabbar.hpp>

namespace PD {
namespace UI7 {
PD_API void TabBar::Begin(u32* selected, float width) {
  this->selected = selected;
  this->width = width;
  tabs.clear();
}

PD_API bool TabBar::Add(const std::string& label) {
  const u32 tid = Strings::FastHashCat("tab", this->GetID(), label);
  const float text = GetFont()->GetTextBounds(label.c_str(), io->FontScale).x;
  if (*selected == 0) *selected = tid;
  tabs.push_back({tid, label, text, text + io->FramePadding.x * 2});
  return *selected == tid;
}

PD_API float TabBar::TabsWidth(bool shrunk) const {
  float res = 0.f;
  for (auto& t : tabs) {
    res += shrunk ? std::min(t.width, io->MinItemWidth) : t.width;
  }
  return tabs.empty() ? 0.f : res + io->ItemSpace.x * (tabs.size() - 1);
}

PD_API void TabBar::Fit() {
  if (tabs.empty()) return;
  bool found = false;
  for (auto& t : tabs) found |= t.id == *selected;
  if (!found) *selected = 0;

  // Only the widest tabs shrink, short ones keep their size
  const float avail = width - io->ItemSpace.x * (tabs.size() - 1);
  float cap = avail / tabs.size();
  while (true) {
    float rest = avail;
    int wide = 0;
    for (auto& t : tabs) {
      if (t.width <= cap) {
        rest -= t.width;
      } else {
        wide++;
      }
    }
    if (!wide || rest / wide <= cap) break;
    cap = rest / wide;
  }
  cap = std::max(cap, io->MinItemWidth);
  for (auto& t : tabs) t.width = std::min(t.width, cap);
}

PD_API void TabBar::HandleInput() {
  /// Ensure to only check input once
  if (inp_done) {
    return;
  }
  hovered = 0;
  fvec4 r(FinalPos(), fvec2(0, size.y));
  for (auto& t : tabs) {
    r.z = t.width;
    if (io->InputHandler.DragObject(t.id, r) && io->InputHandler.DragReleased) {
      *selected = t.id;
    }
    if (io->InputHandler.IsHeld(t.id)) {
      io->InputHandler.ScrollableObject = t.id;
    }
    if (io->InputHandler.IsHovered(t.id, r)) hovered = t.id;
    r.x += t.width + io->ItemSpace.x;
  }
  inp_done = true;
}

PD_API void TabBar::Draw() {
  fvec2 p = FinalPos();
  const float th = size.y - 1;
  list->SetFont(GetFont());
  list->DrawRectFilled(p + fvec2(0, th),
                       fvec2(std::max(width, TabsWidth(false)), 1),
                       io->Theme.Get(UI7Color_TabSelected));
  for (auto& t : tabs) {
    const fvec2 ts(t.width, th);
    UI7Color color = UI7Color_Tab;
    if (t.id == *selected) {
      color = UI7Color_TabSelected;
    } else if (t.id == hovered || io->InputHandler.IsHeld(t.id)) {
      color = UI7Color_TabHovered;
    }
    list->PathRectEx(p, p + ts, io->TabRounding, LiPathRectFlags_KeepBot);
    list->PathFill(io->Theme.Get(color));
    if (io->ShowFrameBorder) {
      list->PathRectEx(p + 0.5f, p + ts - 0.5f, io->TabRounding,
                       LiPathRectFlags_KeepBot);
      list->PathStroke(io->Theme.Get(UI7Color_Border), 1,
                       LiDrawFlags_Close | LiDrawFlags_AA);
    }
    const fvec2 pad = io->FramePadding * fvec2(1.f, 0.5f);
    const bool clip = t.text > t.width - pad.x * 2;
    list->LayerUp();
    if (clip) {
      // Clip rects dont stack, so keep the one of the menu in mind
      float x0 = p.x + pad.x;
      float x1 = p.x + t.width - pad.x;
      float y0 = p.y;
      float y1 = p.y + size.y;
      if (HasClipRect()) {
        x0 = std::max(x0, pClipRect.x);
        x1 = std::min(x1, pClipRect.x + pClipRect.z);
        y0 = std::max(y0, pClipRect.y);
        y1 = std::min(y1, pClipRect.y + pClipRect.w);
      }
      list->PushClipRect(
          fvec4(x0, y0, std::max(0.f, x1 - x0), std::max(0.f, y1 - y0)));
    }
    list->DrawText(p + pad, t.label.c_str(), io->Theme.Get(UI7Color_Text));
    if (clip) list->PopClipRect();
    list->LayerDown();
    p.x += t.width + io->ItemSpace.x;
  }
}

PD_API void TabBar::Update() {
  this->SetSize(fvec2(width, io->ItemRowHeight + io->FramePadding.y + 1));
}
}  // namespace UI7
}  // namespace PD
