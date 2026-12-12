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

  /**
   * Render a Simple Label
   * @param label The text to draw
   */
  void Label(const std::string& label);
  template <typename... Args>
  void Label(std::format_string<Args...> s, Args&&... args) {
    auto r = pIO.LabelPool.Allocate();
    r->SetFmt(pIO, s, std::forward<Args>(args)...);
    pLayout.AddObject(r);
  }
  /**
   * Render a Button
   * @param label The buttons text
   * @return if the button was pressed
   */
  bool Button(const std::string& label);
  /**
   * Render a Checkbox
   * @param label Label of the Checkbox
   * @param v A value to update
   */
  void Checkbox(const std::string& label, bool& v);
  /**
   * Render an Image
   * @param img Texture reference of the image
   * @param size a Custom Size if needed
   */
  void Image(Li::Texture img, fvec2 size = 0.f, Li::Rect uv = fvec4(0));
  /**
   * Render a Drag Object witth any supported type:
   * [`int`, `float`, `double`, `u8`, `u16`, `u32`]
   * @param label Name of the Drag
   * @param data Reference to Data Object (can be multiple as well)
   * @param num_elements Defien the number of Elements in the Data addr
   * @param precission Difine the Format string len for float/double
   */
  template <typename T>
  void DragData(const std::string& label, T* data, size_t num_elms = 1,
                T min = std::numeric_limits<T>::min(),
                T max = std::numeric_limits<T>::max(), T step = 1,
                int precision = 1) {
    u32 id = Strings::FastHashCat("drd", label, (uintptr_t)data);
    Container* r = pLayout.FindObject(id);
    if (!r) {
      r = new UI7::DragData<T>(label, data, num_elms, pIO, min, max, step,
                               precision);
      // Isnt This exactly the same line???
      // r = UI7::DragData<T>::New(label, data, num_elms, pIO, min, max, step,
      //                          precision);
      r->SetID(id);
    }
    pLayout.AddObject(r);
  }
  template <typename T>
  void Slider(const std::string& label, T* data,
              T min = std::numeric_limits<T>::min(),
              T max = std::numeric_limits<T>::max(), int precision = 1) {
    u32 id = Strings::FastHashCat("drd", label, (uintptr_t)data);
    Container* r = pLayout.FindObject(id);
    if (!r) {
      r = new UI7::Slider<T>(label, data, pIO, min, max, precision);
      r->SetID(id);
    }
    pLayout.AddObject(r);
  }
  /**
   * Single line text input
   * @param label Label
   * @param text Text to edit
   * @param hint Hint shown if text is empty
   * @param flags InputText flags
   * @return true if the text changed
   */
  bool InputText(const std::string& label, std::string& text,
                 const std::string& hint = "", UI7InputTextFlags flags = 0);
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
  void pUpdateScrollAnim();  // Update animation
};
}  // namespace UI7
}  // namespace PD