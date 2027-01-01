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

#include <pd_system/hid_nx.hpp>

#ifdef PD_ENABLE_HID_NX
#include <switch.h>

namespace PD {
struct HidNX::Impl {
  PadState Pad;
};

HidNX::HidNX() : HidDriver("HidNX") {
  impl = new Impl;
  pFlags |= PDHidBackendFlags_HasSystemKeyboard;
}

HidNX::~HidNX() { delete impl; }

void HidNX::Update() {
  HidDriver::Update();  // clear stats
}

bool HidNX::SystemKeyboard(std::string& text, const std::string& hint,
                           bool password) {
  // Blocking applet (rendering is paused until it gets closed)
  char buf[256];
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0))) return false;
  if (password) {
    swkbdConfigMakePresetPassword(&kbd);
  } else {
    swkbdConfigMakePresetDefault(&kbd);
  }
  swkbdConfigSetInitialText(&kbd, text.c_str());
  if (!hint.empty()) swkbdConfigSetGuideText(&kbd, hint.c_str());
  Result rc = swkbdShow(&kbd, buf, sizeof(buf));
  swkbdClose(&kbd);
  if (R_FAILED(rc)) return false;  // also returned on cancel
  text = buf;
  return true;
}
}  // namespace PD
#else
namespace PD {

HidNX::HidNX() : HidDriver("HidNX") {}

HidNX::~HidNX() {}

void HidNX::Update() {
  HidDriver::Update();  // clear stats
}

bool HidNX::SystemKeyboard(std::string& text, const std::string& hint,
                           bool password) {
  return false;
}
}  // namespace PD
#endif