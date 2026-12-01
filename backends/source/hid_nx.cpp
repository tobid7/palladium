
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