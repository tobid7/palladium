#pragma once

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

#include <pd/core/core.hpp>
#include <pd/ui7/container/container.hpp>
#include <pd/ui7/flags.hpp>
#include <pd/ui7/io.hpp>

namespace PD {
namespace UI7 {
/** InputText */
class PD_API InputText : public Container {
 public:
  InputText(const std::string& label, std::string* text,
            const std::string& hint, UI7InputTextFlags flags, UI7::IO& io) {
    this->label = label;
    this->text = text;
    this->hint = hint;
    this->flags = flags;
    this->tdim1 = io.Font->GetTextBounds(label.c_str(), 1.f);
  }
  ~InputText() = default;

  void SetFrameWidth(float v) { width = v; }
  float LabelWidth(const UI7::IO& io) const {
    return tdim1.x * io.FontScale + io.ItemSpace.x;
  }

  void SetRef(std::string* t) { text = t; }
  bool ConsumeChanged() {
    bool r = changed;
    changed = false;
    return r;
  }

  void HandleInput() override;
  void Draw() override;
  void Update() override;

 private:
  void pActivate();
  void pDeactivate();
  bool pRepeat(const Hid::Keyboard::Key& k);

  fvec2 tdim1;
  fvec2 tdim;
  float width = 0.f;
  std::string label;
  std::string hint;
  std::string* text = nullptr;
  UI7InputTextFlags flags = 0;
  UI7Color color = UI7Color_FrameBackground;
  size_t cursor = 0;
  bool osk = false;  // OnScreenKeyboard
  bool changed = false;
  Hid::Keyboard::Key repeat_key = 0;
  u64 repeat_time = 0;
};
}  // namespace UI7
}  // namespace PD
