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
#include <pd/ui7/flags.hpp>
#include <pd/ui7/input_api.hpp>
#include <pd/ui7/keyboard.hpp>
#include <pd/ui7/theme.hpp>
#include <pd/ui7/viewport.hpp>

namespace PD {
namespace UI7 {
class Label;
class Image;
class DynObj;
class ProgressBar;
class PD_API IO {
 public:
  IO();
  ~IO();

  /**
   * IO Update Internal Variables
   */
  void Update();

  /**
   * Final Draw List for PD::Li::Gfx::RednerDrawData
   *
   * Possible thanks to the Drawlist::Merge Feature
   */
  Li::Drawlist FDL;
  ViewPort CurrentViewPort;
  // ivec4 CurrentViewPort = ivec4(0, 0, 0, 0);
  std::unordered_map<u32, ViewPort> ViewPorts;
  float Framerate = 0.f;
  float Delta = 0.f;
  u64 LastTime = 0;
  u64 FrameTime = 0;
  TimeStats DeltaStats;
  Timer Time;
  Li::Font* Font = nullptr;
  float FontScale = 0.7f;
  UI7::Theme Theme;
  fvec2 MenuPadding = 5.f;
  fvec2 FramePadding = 5.f;
  float ItemRowHeight = 0.f;
  float FrameRounding = 0.f;
  float TabRounding = 5.f;
  float MenuRounding = 5.f;
  fvec2 ItemSpace = fvec2(5.f, 2.f);
  fvec2 MinSliderDragSize = 10.f;  // Min height (Vt) and Min Width (Hz)
  float MinItemWidth = 50.f;       // Min frame width (Combo, InputText, Slider)
  float ScrollbarSize = 8.f;       // Thickness of menu scrollbars
  float ResizeGripSize = 20.f;     // Size of the menu resize grip
  bool ShowMenuBorder = true;
  bool ShowFrameBorder = false;  // maybe fully implemented...
  bool WrapLabels = false;       // Beta state
  int ColorPickerMode = 0;       // 0 = SV + Hue, 1 = RGBA sliders
  UI7TextInputMode TextInputMode = UI7TextInputMode_Auto;
  float KeyboardScale = 0.f;  // On screen keyboard scale (0 = auto)
  UI7::Keyboard Keyboard;     // On screen keyboard
  float OverScrollMod = 0.15f;
  float ScrollDecay = 0.95f;
  float ScrollThreshold = 6.f;     // Drag distance to scroll on top of a row
  bool FloatingScrollbar = false;  // Scrollbar uses menu padding
  u64 DoubleClickTime = 500;       // Milliseconds
  std::list<std::pair<UI7::ID, Li::Drawlist*>> DrawlistRegestry;
  // Short define for DrawKLstRegestryLast
  std::list<std::pair<UI7::ID, Li::Drawlist*>> pDLRL;
  Li::Drawlist Back;
  Li::Drawlist Front;
  u32 NumVertices = 0;  ///< Debug Vertices Num
  u32 NumIndices = 0;   ///< Debug Indices Num
  std::vector<u32> MenuOrder;
  std::vector<Li::Font*> FontStack;

  // Pools
  PD::Pool<UI7::Label> LabelPool;
  PD::Pool<UI7::Image> ImagePool;
  PD::Pool<UI7::ProgressBar> ProgressBarPool;
  PD::Pool<UI7::DynObj> DynObjPool;

  // DrawlistApi
  void RegisterDrawlist(const UI7::ID& id, Li::Drawlist* v) {
    DrawlistRegestry.push_back(std::make_pair(id, v));
  }

  void AddViewPort(const ID& id, const ivec4& size) {
    if (ViewPorts.count(id.RawID())) {
      return;
    }
    ViewPorts[id.RawID()] = ViewPort(id, size);
  }

  ViewPort& GetViewPort(const ID& id) {
    if (!ViewPorts.count(id.RawID())) {
      static ViewPort err;
      return err;
    }
    return ViewPorts[id.RawID()];
  }

  void PushFont(Li::Font* f) {
    FontStack.push_back(Font);
    Font = f;
  }

  void PopFont() {
    if (!FontStack.empty()) {
      Font = FontStack.back();
      FontStack.pop_back();
    }
  }

  UI7::InputHandler InputHandler;
};
}  // namespace UI7
}  // namespace PD