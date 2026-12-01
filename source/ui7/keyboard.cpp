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

#include <pd/ui7/io.hpp>
#include <pd/ui7/keyboard.hpp>

namespace PD {
namespace UI7 {
/** Key operations */
enum KeyOp : u8 {
  OpAppend,
  OpShift,
  OpBackspace,
  OpEnter,
  OpCancel,
  OpConfirm,
  OpTab,
  OpCaps,
  OpSpace,
  OpLeft,
  OpRight,
};

/** Base geometry (same as the 0.3.2 keyboard) */
constexpr float kBaseW = 320.f;
constexpr float kBaseH = 125.f;
constexpr float kKeysY = 22.f;  // Keys start below the text field
constexpr float kTextH = 13.f;  // Base text height

using KeyDef = Keyboard::KeyDef;

static std::vector<KeyDef> MakeAlpha(const char* r0, const char* r1,
                                     const char* r1e, const char* r2,
                                     const char* r3) {
  std::vector<KeyDef> l;
  auto row = [&](const char* s, float x, float y) {
    for (int i = 0; s[i]; i++) {
      l.push_back({std::string(1, s[i]), x + 20.f * i, y, 18, 18, OpAppend});
    }
  };
  row(r0, 5, 0);
  l.push_back({"<---", 265, 0, 50, 18, OpBackspace});
  l.push_back({"Tab", 5, 20, 40, 18, OpTab});
  row(r1, 47, 20);
  l.push_back({r1e, 287, 20, 28, 18, OpAppend});
  l.push_back({"Caps", 5, 40, 50, 18, OpCaps});
  row(r2, 57, 40);
  l.push_back({"Enter", 277, 40, 38, 18, OpEnter});
  l.push_back({"Shift", 5, 60, 60, 18, OpShift});
  row(r3, 67, 60);
  l.push_back({"Shift", 267, 60, 48, 18, OpShift});
  l.push_back({"Cancel", 5, 80, 70, 18, OpCancel});
  l.push_back({"<", 77, 80, 23, 18, OpLeft});
  l.push_back({"Space", 102, 80, 108, 18, OpSpace});
  l.push_back({">", 212, 80, 23, 18, OpRight});
  l.push_back({"Confirm", 237, 80, 78, 18, OpConfirm});
  return l;
}

static std::vector<KeyDef> MakeNumpad() {
  std::vector<KeyDef> l;
  const float cx[4] = {5, 77, 149, 221};
  const char* rows[3] = {"789", "456", "123"};
  const char* ext[3] = {"", "-", "."};
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 3; c++) {
      l.push_back(
          {std::string(1, rows[r][c]), cx[c], 20.f * r, 70, 18, OpAppend});
    }
    if (r == 0) {
      l.push_back({"<---", cx[3], 0, 94, 18, OpBackspace});
    } else {
      l.push_back({ext[r], cx[3], 20.f * r, 94, 18, OpAppend});
    }
  }
  l.push_back({"<", cx[0], 60, 70, 18, OpLeft});
  l.push_back({"0", cx[1], 60, 70, 18, OpAppend});
  l.push_back({">", cx[2], 60, 70, 18, OpRight});
  l.push_back({",", cx[3], 60, 94, 18, OpAppend});
  l.push_back({"Cancel", 5, 80, 142, 18, OpCancel});
  l.push_back({"Confirm", 149, 80, 166, 18, OpConfirm});
  return l;
}

/** 0 = default, 1 = caps, 2 = shift, 3 = numpad */
static const std::vector<KeyDef>& GetLayout(int idx) {
  static const std::vector<KeyDef> layouts[4] = {
      MakeAlpha("`1234567890-=", "qwertyuiop[]", "\\", "asdfghjkl;'",
                "zxcvbnm,./"),
      MakeAlpha("`1234567890-=", "QWERTYUIOP[]", "\\", "ASDFGHJKL;'",
                "ZXCVBNM,./"),
      MakeAlpha("~!@#$%^&*()_+", "QWERTYUIOP{}", "|", "ASDFGHJKL:\"",
                "ZXCVBNM<>?"),
      MakeNumpad(),
  };
  return layouts[idx];
}

static bool IsNumericChar(char c) {
  return (c >= '0' && c <= '9') || c == '.' || c == ',' || c == '-' || c == '+';
}

int Keyboard::pLayoutIdx() const { return pType == Numpad ? 3 : pMode; }

const KeyDef* Keyboard::pLayout(int& num) const {
  const auto& l = GetLayout(pLayoutIdx());
  num = (int)l.size();
  return l.data();
}

fvec4 Keyboard::pKeyRect(const KeyDef& k) const {
  return fvec4(pPanelPos + fvec2(k.x, k.y + kKeysY) * pScale,
               fvec2(k.w, k.h) * pScale);
}

void Keyboard::pCalcGeometry(IO& io) {
  const ivec4& vp = io.CurrentViewPort.pSize;
  float vw = vp.z - vp.x;
  float vh = vp.w - vp.y;
  pScale = io.KeyboardScale > 0.f ? io.KeyboardScale
                                  : std::min(vw / kBaseW, vh * 0.55f / kBaseH);
  pPanelSize = fvec2(kBaseW, kBaseH) * pScale;
  float fly = std::clamp(pFly.Get(), 0.f, 1.f);
  pPanelPos =
      fvec2(vp.x + (vw - pPanelSize.x) * 0.5f, vp.w - pPanelSize.y * fly);
}

void Keyboard::Open(std::string* text, const std::string& hint, Type type,
                    u32 owner) {
  if (!text) return;
  pText = text;
  pBackup = *text;
  pHint = hint;
  pType = type;
  pOwner = owner;
  pState = None;
  pCursor = text->size();
  pMode = 0;
  pSel = -1;
  pSelInit = false;
  pPressed = -1;
  pClosing = false;
  pEdited = false;
  pFly.As(pFly.EaseOutQuad).From(0.f).To(1.f).In(0.25f);
  // Allow typing with a physical keyboard as well
  pStartedTextInput = false;
  if ((Hid::GetFlags() & PDHidBackendFlags_HasTextInput) &&
      !Hid::IsTextInputActive()) {
    Hid::StartTextInput();
    pStartedTextInput = true;
  }
}

void Keyboard::Close(bool confirm) {
  if (!pText || pClosing) return;
  if (!confirm && *pText != pBackup) {
    *pText = pBackup;
    pEdited = true;
  }
  pState = confirm ? Confirm : Cancel;
  pClosing = true;
  pPressed = -1;
  float cur = pFly.Get();
  pFly.As(pFly.EaseOutQuad).From(cur).To(0.f).In(0.2f);
}

void Keyboard::pInsert(const std::string& s) {
  if (s.empty()) return;
  pText->insert(pCursor, s);
  pCursor += s.size();
  pEdited = true;
}

void Keyboard::pDoOp(int op, const char* key) {
  switch (op) {
    case OpAppend:
      pInsert(key);
      if (pMode == 2) pMode = 0;
      break;
    case OpSpace:
      pInsert(" ");
      break;
    case OpTab:
      pInsert("\t");
      break;
    case OpBackspace:
      if (pCursor > 0) {
        size_t p = Strings::U8Prev(*pText, pCursor);
        pText->erase(p, pCursor - p);
        pCursor = p;
        pEdited = true;
      }
      break;
    case OpLeft:
      pCursor = Strings::U8Prev(*pText, pCursor);
      break;
    case OpRight:
      pCursor = Strings::U8Next(*pText, pCursor);
      break;
    case OpShift:
      pMode = pMode == 2 ? 0 : 2;
      break;
    case OpCaps:
      pMode = pMode == 1 ? 0 : 1;
      break;
    case OpEnter:
    case OpConfirm:
      Close(true);
      break;
    case OpCancel:
      Close(false);
      break;
    default:
      break;
  }
}

void Keyboard::pMoveSelector() {
  int num;
  const KeyDef* keys = pLayout(num);
  const KeyDef& k = keys[pSel];
  fvec2 tp(k.x, k.y);
  fvec2 ts(k.w, k.h);
  if (!pSelInit) {
    pSelPos.As(pSelPos.Linear).From(tp + ts * 0.5f).To(tp).In(0.1f);
    pSelSize.As(pSelSize.Linear).From(fvec2(0.f)).To(ts).In(0.1f);
    pSelInit = true;
    return;
  }
  fvec2 cp = pSelPos.Get();
  fvec2 cs = pSelSize.Get();
  pSelPos.From(cp).To(tp).In(0.1f);
  pSelSize.From(cs).To(ts).In(0.1f);
}

void Keyboard::pMove(int dx, int dy) {
  int num;
  const KeyDef* keys = pLayout(num);
  if (pSel < 0 || pSel >= num) {
    pSel = 0;
    pMoveSelector();
    return;
  }
  const KeyDef& c = keys[pSel];
  if (dy != 0) {
    std::vector<float> rows;
    for (int i = 0; i < num; i++) {
      if (std::find(rows.begin(), rows.end(), keys[i].y) == rows.end()) {
        rows.push_back(keys[i].y);
      }
    }
    std::sort(rows.begin(), rows.end());
    int ri = (int)(std::find(rows.begin(), rows.end(), c.y) - rows.begin());
    int n = (int)rows.size();
    float ty = rows[((ri + dy) % n + n) % n];
    float cx = c.x + c.w * 0.5f;
    float best = std::numeric_limits<float>::max();
    for (int i = 0; i < num; i++) {
      if (keys[i].y != ty) continue;
      float d = std::abs(keys[i].x + keys[i].w * 0.5f - cx);
      if (d < best) {
        best = d;
        pSel = i;
      }
    }
  } else if (dx != 0) {
    std::vector<int> row;
    for (int i = 0; i < num; i++) {
      if (keys[i].y == c.y) row.push_back(i);
    }
    std::sort(row.begin(), row.end(),
              [&](int a, int b) { return keys[a].x < keys[b].x; });
    int pi = (int)(std::find(row.begin(), row.end(), pSel) - row.begin());
    int n = (int)row.size();
    pSel = row[((pi + dx) % n + n) % n];
  }
  pMoveSelector();
}

void Keyboard::Update(IO& io) {
  // The keyboard locks the Hid at the end of Draw so the app does not
  // receive its input (like 0.3.2). Unlock for our own (and UI7s) update
  if (pHidLocked) {
    Hid::Unlock();
    pHidLocked = false;
  }
  if (!pText) return;
  pFly.Update(io.Delta);
  pSelPos.Update(io.Delta);
  pSelSize.Update(io.Delta);
  if (pClosing) {
    if (pFly.IsFinished()) {
      if (pStartedTextInput) Hid::StopTextInput();
      pStartedTextInput = false;
      pText = nullptr;
      pClosing = false;
    }
    return;
  }
  pCalcGeometry(io);
  if (!pFly.IsFinished()) return;

  using E = Hid::Event;
  using G = Hid::Gamepad;
  using K = Hid::Keyboard;
  int num;
  const KeyDef* keys = pLayout(num);

  /** Physical keyboard */
  if (pStartedTextInput) {
    const std::string& t = Hid::GetTextInput();
    if (pType == Numpad) {
      for (char c : t) {
        if (IsNumericChar(c)) pInsert(std::string(1, c));
      }
    } else {
      pInsert(t);
    }
    if (Hid::IsEvent(E::Down, K::Backspace)) pDoOp(OpBackspace, "");
    if (Hid::IsEvent(E::Down, K::Left)) pDoOp(OpLeft, "");
    if (Hid::IsEvent(E::Down, K::Right)) pDoOp(OpRight, "");
    if (Hid::IsEvent(E::Down, K::Home)) pCursor = 0;
    if (Hid::IsEvent(E::Down, K::End)) pCursor = pText->size();
    if (Hid::IsEvent(E::Down, K::Enter)) pDoOp(OpConfirm, "");
    if (Hid::IsEvent(E::Down, K::Escape)) pDoOp(OpCancel, "");
    if (pClosing) return;
  }

  if (Hid::IsEvent(E::Down, G::Touch) || Hid::IsEvent(E::Down, K::MouseLeft)) {
    pPressed = -1;
    for (int i = 0; i < num; i++) {
      if (Li::Math::InBounds(Hid::MousePos(), pKeyRect(keys[i]))) {
        pPressed = i;
        break;
      }
    }
  } else if ((Hid::IsEvent(E::Up, G::Touch) ||
              Hid::IsEvent(E::Up, K::MouseLeft)) &&
             pPressed >= 0) {
    int p = pPressed;
    pPressed = -1;
    if (p < num && Li::Math::InBounds(Hid::MousePosLast(), pKeyRect(keys[p]))) {
      pDoOp(keys[p].op, keys[p].k.c_str());
      return;
    }
  }

  /** Gamepad */
  if (Hid::IsEvent(E::Down, G::Up)) pMove(0, -1);
  if (Hid::IsEvent(E::Down, G::Down)) pMove(0, 1);
  if (Hid::IsEvent(E::Down, G::Left)) pMove(-1, 0);
  if (Hid::IsEvent(E::Down, G::Right)) pMove(1, 0);
  if (pSel >= 0 && pSel < num && Hid::IsEvent(E::Up, G::A)) {
    pDoOp(keys[pSel].op, keys[pSel].k.c_str());
  } else if (Hid::IsEvent(E::Down, G::B)) {
    pDoOp(OpBackspace, "");
  } else if (Hid::IsEvent(E::Down, G::Y)) {
    if (pType != Numpad) pDoOp(OpSpace, "");
  } else if (Hid::IsEvent(E::Down, G::X)) {
    pDoOp(OpCancel, "");
  } else if (Hid::IsEvent(E::Down, G::Start)) {
    pDoOp(OpConfirm, "");
  } else if (Hid::IsEvent(E::Down, G::L)) {
    if (pType != Numpad) pDoOp(OpShift, "");
  } else if (Hid::IsEvent(E::Down, G::R)) {
    if (pType != Numpad) pDoOp(OpCaps, "");
  }
}

void Keyboard::Draw(IO& io, Li::Drawlist& target) {
  if (!pText || !io.Font) return;
  pCalcGeometry(io);
  const Theme& th = io.Theme;
  const ivec4& vp = io.CurrentViewPort.pSize;
  const float s = pScale;
  const float p = std::clamp(pFly.Get(), 0.f, 1.f);
  const float fs = kTextH * s / (float)io.Font->DefaultPixelHeight;
  Li::Drawlist& l = pList;
  l.SetFont(io.Font);
  l.SetFontscale(fs);

  // Dim everything behind the keyboard
  l.SetLayer(0);
  l.DrawRectFilled(fvec2(vp.x, vp.y), fvec2(vp.z - vp.x, vp.w - vp.y),
                   PD::Color(0, 0, 0, (int)(120.f * p)));
  // Panel
  l.SetLayer(1);
  l.DrawRectFilled(pPanelPos, pPanelSize, th.Get(UI7Color_Background));

  // Text field
  fvec4 tf(pPanelPos + fvec2(5, 2) * s, fvec2(310, 18) * s);
  l.DrawRectFilled(fvec2(tf.x, tf.y), fvec2(tf.z, tf.w),
                   th.Get(UI7Color_FrameBackground));
  l.SetLayer(3);
  l.PushClipRect(tf);
  fvec2 tp = fvec2(tf.x, tf.y) + fvec2(3 * s, (tf.w - kTextH * s) * 0.5f);
  float cx = 0.f;
  if (pText->empty()) {
    if (!pHint.empty()) {
      l.DrawText(tp, pHint.c_str(), th.Get(UI7Color_TextDead));
    }
  } else {
    std::string disp =
        pType == Password ? std::string(Strings::U8Count(*pText), '*') : *pText;
    size_t cb = pType == Password ? Strings::U8Count(*pText, pCursor) : pCursor;
    cx = io.Font->GetTextBounds(disp.substr(0, cb).c_str(), fs).x;
    float off = std::max(0.f, cx - (tf.z - 6 * s));
    cx -= off;
    l.DrawText(tp - fvec2(off, 0), disp.c_str(), th.Get(UI7Color_Text));
  }
  if ((PD::Os::GetTime() / 500) % 2 == 0) {
    l.DrawRectFilled(tp + fvec2(cx, 0), fvec2(std::max(1.f, s), kTextH * s),
                     th.Get(UI7Color_Text));
  }
  l.PopClipRect();

  // Keys
  int num;
  const KeyDef* keys = pLayout(num);
  int li = pLayoutIdx();
  if (pLabelFont != io.Font) {
    for (auto& it : pLabelDim) it.clear();
    pLabelFont = io.Font;
  }
  auto& dims = pLabelDim[li];
  if ((int)dims.size() != num) {
    dims.resize(num);
    for (int i = 0; i < num; i++) {
      dims[i] = io.Font->GetTextBounds(keys[i].k.c_str(), 1.f);
    }
  }
  bool held = Hid::IsEvent(Hid::Event::Held, Hid::Gamepad::Touch) ||
              Hid::IsEvent(Hid::Event::Held, Hid::Keyboard::MouseLeft);
  bool aheld = Hid::IsEvent(Hid::Event::Held, Hid::Gamepad::A);
  bool mouse = Hid::GetFlags() & PDHidBackendFlags_HasMouse;
  for (int i = 0; i < num; i++) {
    const KeyDef& k = keys[i];
    fvec4 r = pKeyRect(k);
    bool in = Li::Math::InBounds(Hid::MousePos(), r);
    UI7Color c = UI7Color_Button;
    if ((i == pPressed && held && in) || (i == pSel && aheld) ||
        (k.op == OpShift && pMode == 2) || (k.op == OpCaps && pMode == 1)) {
      c = UI7Color_ButtonActive;
    } else if (mouse && in && !pClosing) {
      c = UI7Color_ButtonHovered;
    }
    l.SetLayer(2);
    l.DrawRectFilled(fvec2(r.x, r.y), fvec2(r.z, r.w), th.Get(c));
    l.SetLayer(3);
    l.DrawText(fvec2(r.x, r.y) + (fvec2(r.z, r.w) - dims[i] * fs) * 0.5f,
               k.k.c_str(), th.Get(UI7Color_Text));
  }
  // Gamepad selector
  if (pSel >= 0 && pSelInit) {
    l.SetLayer(4);
    fvec2 sp = pPanelPos + (pSelPos.Get() + fvec2(0, kKeysY)) * s;
    l.DrawRect(sp - fvec2(1.f), pSelSize.Get() * s + fvec2(2.f),
               th.Get(UI7Color_Selector), 2);
  }
  target.Merge(l);
  // Lock until the next Update (released once the keyboard is closed)
  if (!Hid::IsLocked()) {
    Hid::Lock();
    pHidLocked = true;
  }
}
}  // namespace UI7
}  // namespace PD
