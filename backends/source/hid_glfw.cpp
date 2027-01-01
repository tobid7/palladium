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

#include <pd_system/hid_glfw.hpp>
#ifdef PD_ENABLE_HID_GLFW
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace PD {
struct HidGlfw::Impl {
  GLFWwindow* Win;
  int PrevState;
  std::unordered_map<int, int> PrevStates;
  std::unordered_map<int, int> GPPrevStates;
  std::vector<std::pair<int, HidInternal::Keyboard::Key>> KeyMap;
  GLFWcharfun OldTextCB = nullptr;
  std::string TextQueue;
  bool InTextMode = false;
};

static std::unordered_map<GLFWwindow*, HidGlfw::Impl*>& GlfwImpls() {
  static auto* m = new std::unordered_map<GLFWwindow*, HidGlfw::Impl*>();
  return *m;
}

static void AppendUtf8(std::string& s, unsigned int c) {
  if (c < 0x80) {
    s += (char)c;
  } else if (c < 0x800) {
    s += (char)(0xC0 | (c >> 6));
    s += (char)(0x80 | (c & 0x3F));
  } else if (c < 0x10000) {
    s += (char)(0xE0 | (c >> 12));
    s += (char)(0x80 | ((c >> 6) & 0x3F));
    s += (char)(0x80 | (c & 0x3F));
  } else {
    s += (char)(0xF0 | (c >> 18));
    s += (char)(0x80 | ((c >> 12) & 0x3F));
    s += (char)(0x80 | ((c >> 6) & 0x3F));
    s += (char)(0x80 | (c & 0x3F));
  }
}

static void GlfwCharCB(GLFWwindow* win, unsigned int c) {
  auto& impls = GlfwImpls();
  auto it = impls.find(win);
  if (it == impls.end()) return;
  if (it->second->InTextMode) AppendUtf8(it->second->TextQueue, c);
  if (it->second->OldTextCB) it->second->OldTextCB(win, c);
}

constexpr int KEY_BASE = GLFW_GAMEPAD_BUTTON_LAST;
constexpr int KEY_LSTICK_LEFT = KEY_BASE + 1;
constexpr int KEY_LSTICK_RIGHT = KEY_BASE + 2;
constexpr int KEY_LSTICK_UP = KEY_BASE + 3;
constexpr int KEY_LSTICK_DOWN = KEY_BASE + 4;
constexpr int KEY_RSTICK_LEFT = KEY_BASE + 5;
constexpr int KEY_RSTICK_RIGHT = KEY_BASE + 6;
constexpr int KEY_RSTICK_UP = KEY_BASE + 7;
constexpr int KEY_RSTICK_DOWN = KEY_BASE + 8;
constexpr int KEY_LEFT_TRIGGER = KEY_BASE + 9;
constexpr int KEY_RIGHT_TRIGGER = KEY_BASE + 10;
constexpr int KEY_LAST = KEY_RIGHT_TRIGGER;

HidGlfw::HidGlfw(GLFWwindow* win) : HidDriver("HidGlfw") {
  impl = new Impl;
  impl->Win = win;
  impl->PrevState = GLFW_RELEASE;
  GlfwImpls()[win] = impl;
  impl->OldTextCB = glfwSetCharCallback(win, GlfwCharCB);

  pFlags |= PDHidBackendFlags_HasMouse;
  pFlags |= PDHidBackendFlags_HasKeyboard;
#ifndef __SWITCH__
  pFlags |= PDHidBackendFlags_HasTextInput;
#endif
  using K = HidInternal::Keyboard;
  impl->KeyMap = {
      {GLFW_KEY_ESCAPE, K::Escape},
      {GLFW_KEY_Q, K::Q},
      {GLFW_KEY_W, K::W},
      {GLFW_KEY_E, K::E},
      {GLFW_KEY_R, K::R},
      {GLFW_KEY_T, K::T},
      {GLFW_KEY_Z, K::Z},
      {GLFW_KEY_U, K::U},
      {GLFW_KEY_I, K::I},
      {GLFW_KEY_O, K::O},
      {GLFW_KEY_P, K::P},
      {GLFW_KEY_A, K::A},
      {GLFW_KEY_S, K::S},
      {GLFW_KEY_D, K::D},
      {GLFW_KEY_F, K::F},
      {GLFW_KEY_G, K::G},
      {GLFW_KEY_H, K::H},
      {GLFW_KEY_J, K::J},
      {GLFW_KEY_K, K::K},
      {GLFW_KEY_L, K::L},
      {GLFW_KEY_Y, K::Y},
      {GLFW_KEY_X, K::X},
      {GLFW_KEY_C, K::C},
      {GLFW_KEY_V, K::V},
      {GLFW_KEY_B, K::B},
      {GLFW_KEY_N, K::N},
      {GLFW_KEY_M, K::M},
      {GLFW_KEY_1, K::_1},
      {GLFW_KEY_2, K::_2},
      {GLFW_KEY_3, K::_3},
      {GLFW_KEY_4, K::_4},
      {GLFW_KEY_5, K::_5},
      {GLFW_KEY_6, K::_6},
      {GLFW_KEY_7, K::_7},
      {GLFW_KEY_8, K::_8},
      {GLFW_KEY_9, K::_9},
      {GLFW_KEY_0, K::_0},
      {GLFW_KEY_F1, K::F1},
      {GLFW_KEY_F2, K::F2},
      {GLFW_KEY_F3, K::F3},
      {GLFW_KEY_F4, K::F4},
      {GLFW_KEY_F5, K::F5},
      {GLFW_KEY_F6, K::F6},
      {GLFW_KEY_F7, K::F7},
      {GLFW_KEY_F8, K::F8},
      {GLFW_KEY_F9, K::F9},
      {GLFW_KEY_F10, K::F10},
      {GLFW_KEY_F11, K::F11},
      {GLFW_KEY_F12, K::F12},
      {GLFW_KEY_BACKSPACE, K::Backspace},
      {GLFW_KEY_ENTER, K::Enter},
      {GLFW_KEY_KP_ENTER, K::Enter},
      {GLFW_KEY_TAB, K::Tab},
      {GLFW_KEY_DELETE, K::Delete},
      {GLFW_KEY_LEFT, K::Left},
      {GLFW_KEY_RIGHT, K::Right},
      {GLFW_KEY_UP, K::Up},
      {GLFW_KEY_DOWN, K::Down},
      {GLFW_KEY_HOME, K::Home},
      {GLFW_KEY_END, K::End},
      {GLFW_KEY_LEFT_SHIFT, K::Shift},
      {GLFW_KEY_RIGHT_SHIFT, K::Shift},
      {GLFW_KEY_LEFT_CONTROL, K::Ctrl},
      {GLFW_KEY_RIGHT_CONTROL, K::Ctrl},
      {GLFW_KEY_LEFT_ALT, K::Alt},
      {GLFW_KEY_RIGHT_ALT, K::Alt},
      {GLFW_KEY_SPACE, K::Space},
  };
  for (auto& it : impl->KeyMap) {
    impl->PrevStates[it.first] = GLFW_RELEASE;
  }
  if (glfwJoystickPresent(GLFW_JOYSTICK_1)) {
    pFlags |= PDHidBackendFlags_HasGamepad;
  }
  pGamepad[GLFW_GAMEPAD_BUTTON_A] = HidInternal::Gamepad::A;
  pGamepad[GLFW_GAMEPAD_BUTTON_B] = HidInternal::Gamepad::B;
  pGamepad[GLFW_GAMEPAD_BUTTON_X] = HidInternal::Gamepad::X;
  pGamepad[GLFW_GAMEPAD_BUTTON_Y] = HidInternal::Gamepad::Y;
  pGamepad[GLFW_GAMEPAD_BUTTON_START] = HidInternal::Gamepad::Start;
  pGamepad[GLFW_GAMEPAD_BUTTON_BACK] = HidInternal::Gamepad::Select;
  pGamepad[GLFW_GAMEPAD_BUTTON_DPAD_LEFT] = HidInternal::Gamepad::DLeft;
  pGamepad[GLFW_GAMEPAD_BUTTON_DPAD_RIGHT] = HidInternal::Gamepad::DRight;
  pGamepad[GLFW_GAMEPAD_BUTTON_DPAD_UP] = HidInternal::Gamepad::DUp;
  pGamepad[GLFW_GAMEPAD_BUTTON_DPAD_DOWN] = HidInternal::Gamepad::DDown;
  pGamepad[GLFW_GAMEPAD_BUTTON_LEFT_BUMPER] = HidInternal::Gamepad::L;
  pGamepad[GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER] = HidInternal::Gamepad::R;
  pGamepad[GLFW_GAMEPAD_BUTTON_LEFT_THUMB] = HidInternal::Gamepad::LStick;
  pGamepad[GLFW_GAMEPAD_BUTTON_RIGHT_THUMB] = HidInternal::Gamepad::RStick;
  pGamepad[KEY_LEFT_TRIGGER] = HidInternal::Gamepad::ZL;
  pGamepad[KEY_RIGHT_TRIGGER] = HidInternal::Gamepad::ZR;
  pGamepad[KEY_LSTICK_LEFT] = HidInternal::Gamepad::CPLeft;
  pGamepad[KEY_LSTICK_RIGHT] = HidInternal::Gamepad::CPRight;
  pGamepad[KEY_LSTICK_UP] = HidInternal::Gamepad::CPUp;
  pGamepad[KEY_LSTICK_DOWN] = HidInternal::Gamepad::CPDown;
  pGamepad[KEY_RSTICK_LEFT] = HidInternal::Gamepad::CSLeft;
  pGamepad[KEY_RSTICK_RIGHT] = HidInternal::Gamepad::CSRight;
  pGamepad[KEY_RSTICK_UP] = HidInternal::Gamepad::CSUp;
  pGamepad[KEY_RSTICK_DOWN] = HidInternal::Gamepad::CSDown;
  for (int i = 0; i <= KEY_LAST; i++) {
    impl->GPPrevStates[i] = 0;
  }
}

void HidGlfw::Deinit() {
  if (!impl || !impl->Win) return;
  glfwSetCharCallback(impl->Win, impl->OldTextCB);
  GlfwImpls().erase(impl->Win);
  impl->Win = nullptr;
}

HidGlfw::~HidGlfw() {
  if (impl && impl->Win) GlfwImpls().erase(impl->Win);
  delete impl;
}

void HidGlfw::StartTextInput() {
  HidDriver::StartTextInput();
  impl->InTextMode = true;
  impl->TextQueue.clear();
}

void HidGlfw::StopTextInput() {
  HidDriver::StopTextInput();
  impl->InTextMode = false;
  impl->TextQueue.clear();
}

void HidGlfw::Update() {
  HidDriver::Update();     // clear stats
  if (!impl->Win) return;  // Deinit already called
  GLFWgamepadstate gpstate;
  int gps = glfwGetGamepadState(GLFW_JOYSTICK_1, &gpstate);
  if (gps == GLFW_TRUE) {
    HandleAxisKey(gpstate, KEY_LEFT_TRIGGER, GLFW_GAMEPAD_AXIS_LEFT_TRIGGER,
                  false);
    HandleAxisKey(gpstate, KEY_RIGHT_TRIGGER, GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER,
                  false);
    HandleAxisKey(gpstate, KEY_LSTICK_LEFT, GLFW_GAMEPAD_AXIS_LEFT_X, true);
    HandleAxisKey(gpstate, KEY_LSTICK_RIGHT, GLFW_GAMEPAD_AXIS_LEFT_X, false);
    HandleAxisKey(gpstate, KEY_LSTICK_UP, GLFW_GAMEPAD_AXIS_LEFT_Y, true);
    HandleAxisKey(gpstate, KEY_LSTICK_DOWN, GLFW_GAMEPAD_AXIS_LEFT_Y, false);
    HandleAxisKey(gpstate, KEY_RSTICK_LEFT, GLFW_GAMEPAD_AXIS_RIGHT_X, true);
    HandleAxisKey(gpstate, KEY_RSTICK_RIGHT, GLFW_GAMEPAD_AXIS_RIGHT_X, false);
    HandleAxisKey(gpstate, KEY_RSTICK_UP, GLFW_GAMEPAD_AXIS_RIGHT_Y, true);
    HandleAxisKey(gpstate, KEY_RSTICK_DOWN, GLFW_GAMEPAD_AXIS_RIGHT_Y, false);
    pLStick[0].x = gpstate.axes[GLFW_GAMEPAD_AXIS_LEFT_X];
    pLStick[0].y = gpstate.axes[GLFW_GAMEPAD_AXIS_LEFT_Y];
    pRStick[0].x = gpstate.axes[GLFW_GAMEPAD_AXIS_RIGHT_X];
    pRStick[0].y = gpstate.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y];
    for (int i = 0; i <= GLFW_GAMEPAD_BUTTON_LAST; i++) {
      if (gpstate.buttons[i] == GLFW_PRESS) {
        if (impl->GPPrevStates[i] == GLFW_RELEASE) {
          pGamepadEvents[0][Event::Down] |= pGamepad[i];
        }
        pGamepadEvents[0][Event::Held] |= pGamepad[i];
      } else if (gpstate.buttons[i] == GLFW_RELEASE &&
                 impl->GPPrevStates[i] == GLFW_PRESS) {
        pGamepadEvents[0][Event::Up] |= pGamepad[i];
      }
      impl->GPPrevStates[i] = gpstate.buttons[i];
    }
  }
  int state = glfwGetMouseButton(impl->Win, GLFW_MOUSE_BUTTON_LEFT);
  if (state == GLFW_PRESS) {
    if (impl->PrevState == GLFW_RELEASE) {
      pGamepadEvents[0][Event::Down] |= HidInternal::Touch;
      pKeyboardEvents[0][Event::Down] |= HidInternal::Keyboard::MouseLeft;
    }
    pGamepadEvents[0][Event::Held] |= HidInternal::Touch;
    pKeyboardEvents[0][Event::Held] |= HidInternal::Keyboard::MouseLeft;
  } else if (state == GLFW_RELEASE && impl->PrevState == GLFW_PRESS) {
    pGamepadEvents[0][Event::Up] |= HidInternal::Touch;
    pKeyboardEvents[0][Event::Up] |= HidInternal::Keyboard::MouseLeft;
  }
  // Keyboard keys
  for (auto& it : impl->KeyMap) {
    int ks = glfwGetKey(impl->Win, it.first);
    int& prev = impl->PrevStates[it.first];
    if (ks == GLFW_PRESS) {
      if (prev == GLFW_RELEASE) pKeyboardEvents[0][Event::Down] |= it.second;
      pKeyboardEvents[0][Event::Held] |= it.second;
    } else if (prev == GLFW_PRESS) {
      pKeyboardEvents[0][Event::Up] |= it.second;
    }
    prev = ks;
  }
  if (impl->InTextMode) {
    pText.swap(impl->TextQueue);
    impl->TextQueue.clear();
  }

  impl->PrevState = state;
  // if (pLocked) {
  //   SwapTab();
  // }
  double x, y;
  glfwGetCursorPos(impl->Win, &x, &y);
  pMouse[0] = fvec2(x, y);
}

void HidGlfw::HandleAxisKey(GLFWgamepadstate s, int iK, int eA, bool negative) {
  if (s.axes[eA] <= 1.f && s.axes[eA] >= -1.f) {
    if (s.axes[eA] > 0.05f && !negative) {
      if (impl->GPPrevStates[iK] == GLFW_RELEASE) {
        pGamepadEvents[0][Event::Down] |= pGamepad[iK];
      }
      pGamepadEvents[0][Event::Held] |= pGamepad[iK];
    }
    if (s.axes[eA] < -0.05f && negative) {
      if (impl->GPPrevStates[iK] == GLFW_RELEASE) {
        pGamepadEvents[0][Event::Down] |= pGamepad[iK];
      }
      pGamepadEvents[0][Event::Held] |= pGamepad[iK];
    }
  }
  impl->GPPrevStates[iK] = (s.axes[eA] <= -0.05 && s.axes[eA] >= 0.05 &&
                            s.axes[eA] >= -1.f && s.axes[eA] <= 1);
}
}  // namespace PD
#else
struct GLFWgamepadstate {};
namespace PD {

HidGlfw::HidGlfw(GLFWwindow* win) : HidDriver("HidGlfw") {}

HidGlfw::~HidGlfw() {}
void HidGlfw::Deinit() {}

void HidGlfw::Update() {
  HidDriver::Update();  // clear stats
}
void HidGlfw::StartTextInput() {}
void HidGlfw::StopTextInput() {}
void HidGlfw::HandleAxisKey(GLFWgamepadstate s, int iK, int eA, bool negative) {
}
}  // namespace PD
#endif