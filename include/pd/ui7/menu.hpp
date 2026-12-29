#pragma once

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

#include <pd/core/core.hpp>
#include <pd/pd_p_api.hpp>
#include <pd/ui7/containers.hpp>
#include <pd/ui7/io.hpp>
#include <pd/ui7/layout.hpp>

#include "pd/ui7/container/dragdata.hpp"

namespace PD {
namespace UI7 {
class Context;
class PD_API Menu {
 public:
  Menu(const UI7::ID& id, UI7::IO& pIO);
  ~Menu() {}

  void Label(const std::string& label) { pLayout.Label(label); }
  template <typename... Args>
  void Label(std::format_string<Args...> s, Args&&... args) {
    pLayout.Label(s, std::forward<Args>(args)...);
  }
  bool Button(const std::string& label) { return pLayout.Button(label); }
  bool Selectable(const std::string& label, bool selected = false) {
    return pLayout.Selectable(label, selected);
  }
  void Checkbox(const std::string& label, bool& v) {
    pLayout.Checkbox(label, v);
  }
  void Image(Li::Texture img, fvec2 size = 0.f, Li::Rect uv = fvec4(0)) {
    pLayout.Image(img, size, uv);
  }
  void ProgressBar(float value, std::string_view label = {},
                   float width = 0.f) {
    pLayout.ProgressBar(value, label, width);
  }
  template <typename T>
  void DragData(const std::string& label, T* data, size_t num_elms = 1,
                T min = std::numeric_limits<T>::lowest(),
                T max = std::numeric_limits<T>::max(), T step = 1,
                int precision = 1) {
    pLayout.DragData(label, data, num_elms, min, max, step, precision);
  }
  template <typename T>
  void Slider(const std::string& label, T* data,
              T min = std::numeric_limits<T>::min(),
              T max = std::numeric_limits<T>::max(), int precision = 1) {
    pLayout.Slider(label, data, min, max, precision);
  }
  bool InputText(const std::string& label, std::string& text,
                 const std::string& hint = "", UI7InputTextFlags flags = 0) {
    return pLayout.InputText(label, text, hint, flags);
  }
  void BeginTabBar(const ID& id) { pLayout.BeginTabBar(id); }
  bool Tab(const std::string& label) { return pLayout.Tab(label); }
  void EndTabBar() { pLayout.EndTabBar(); }
  /**
   * Render a Dropdown with custom content
   * @param label Title
   * @param preview Text shown in the closed state
   * @return Popup menu (nullptr if closed), requires EndCombo
   */
  Menu* BeginCombo(const std::string& label, std::string_view preview);
  void EndCombo() { EndPopup(); }
  /**
   * Render a Dropdown (Combo)
   * @param label Title
   * @param current Index of selected item
   * @param items List of strings (array, vector, ...)
   * @return true if the selection changed
   */
  template <typename T>
  bool Combo(const std::string& label, int& current, const T& items) {
    const int count = static_cast<int>(std::size(items));
    std::string_view preview;
    if (current >= 0 && current < count) preview = items[current];
    Menu* p = BeginCombo(label, preview);
    if (!p) return false;
    bool changed = false;
    for (int i = 0; i < count; i++) {
      if (p->Selectable(items[i], i == current)) {
        changed = i != current;
        current = i;
        p->CloseCurrentPopup();
      }
    }
    EndCombo();
    return changed;
  }
  void ColorEdit(const std::string& label, u32& clr);
  void ColorPicker(const std::string& label, u32& clr,
                   const u32* backup = nullptr);

  /** Popups (forwarded to the Context) */
  void OpenPopup(const ID& id);
  void OpenPopup(const ID& id, const fvec2& pos);
  Menu* BeginPopup(const ID& id);
  void EndPopup();
  void CloseCurrentPopup();
  bool IsPopup() const { return Flags & UI7MenuFlags_Popup; }
  void SameLine() { pLayout.SameLine(); }
  void Separator();
  void SeparatorText(const std::string& label);
  bool BeginTreeNode(const ID& id);
  void EndTreeNode();

  void HandleFocus();
  fvec4 pMenuArea() const;
  void HandleTitlebarActions();
  void DrawBaseLayout();

  void AddObject(PD::UI7::Container* obj) { pLayout.AddObject(obj); }
  void AddObjectEx(PD::UI7::Container* obj, PD::u32 flags) {
    pLayout.AddObjectEx(obj, flags);
  }
  Container* FindObject(u32 id) { return pLayout.FindObject(id); }

  void PushFont(Li::Font* f) { pIO.PushFont(f); }
  void PopFont() { pIO.PopFont(); }

  void Update();

  void SetSize(PD::fvec2 size) { pLayout.SetSize(size); }
  void SetPosition(PD::fvec2 pos) { pLayout.SetPosition(pos); }
  const PD::fvec2& GetSize() const { return pLayout.GetSize(); }
  const PD::fvec2& GetPosition() const { return pLayout.GetPosition(); }

  /** Scrolling */

  /**
   * Animated scroll to position (only in range of course)
   * @param pos target pos
   * @param seconds Duration (0 -> instant)
   */
  void ScrollTo(const fvec2& pos, float seconds = 0.25f);
  bool IsAnimatedScroll() const { return pScrollAnimActive; }
  const fvec2& GetScrollOffset() const { return pLayout.GetScrollOffset(); }
  const fvec2& GetScrollMax() const { return pLayout.GetScrollMax(); }
  bool HasVerticalScrollbar() const { return pLayout.HasVerticalScrollbar(); }
  bool HasHorizontalScrollbar() const {
    return pLayout.HasHorizontalScrollbar();
  }

  /** Window state */

  void SetMaximized(bool v);
  bool IsMaximized() const { return pIsMaximized; }
  void SetMinimized(bool v) { pIsMinimized = v; }
  bool IsMinimized() const { return pIsMinimized; }
  bool IsCollapsed() const { return !pIsOpen; }

  /** Symbols */
  void pCollapseSym();
  void pTitlebar();

  /** Data Section */

  UI7MenuFlags Flags = 0;
  Context* pCtx = nullptr;
  Layout pLayout;
  IO& pIO;
  ID pID;
  bool* pIsShown = nullptr;
  bool pIsOpen = true;
  bool pIsMaximized = false;
  bool pIsMinimized = false;
  fvec2 pRestorePos;
  fvec2 pRestoreSize;
  std::unordered_map<u32, bool> pTreeNodes;
  fvec2 TempScrollXY;

  // Animatet scrolling like in 0.3.2 but now withh horizontal support
  Tween<float> pScrollAnim;
  bool pScrollAnimActive = false;
  fvec2 pScrollFrom;
  fvec2 pScrollTarget;

  float TitleBarHeight = 0.f;

 private:
  // Titlebar buttons
  enum TitleButton {
    TitleButton_Close,
    TitleButton_Maximize,
    TitleButton_Minimize,
  };
  // Titlebar button size
  fvec2 pTitleButtonSize() const;
  // Position of a button (dont render on false)
  bool pTitleButtonPos(TitleButton b, fvec2& pos) const;
  // Count Titlebar buttons
  int pNumTitleButtons() const;
  // Draws hover/held background and returns the sym color
  u32 pTitleSym(Li::Drawlist* l, const std::string& n, const fvec2& p);
  bool pCanResize() const {
    return !(Flags & (UI7MenuFlags_NoResize | UI7MenuFlags_AlwaysAutoSize)) &&
           !pIsMaximized;
  }
  float pRounding() const;   // Corner rounding (0 if maximized)
  void pUpdateScrollAnim();  // Update animation
};
}  // namespace UI7
}  // namespace PD