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
#include <pd/core/tween.hpp>
#include <pd/lithium/lithium.hpp>
#include <pd/pd_p_api.hpp>

namespace PD {
namespace UI7 {
class IO;

/**
 * Palaldium 0.3.2 OnScreen Keyboard 
 */
class PD_API Keyboard {
 public:
  /** Keyboard Type */
  enum Type {
    Default,   ///< Default Keyboard
    Numpad,    ///< Numpad
    Password,  ///< Default keyboard but only `*` syms
  };
  enum State {
    None,     ///< Idle mode
    Cancel,   ///< cancel
    Confirm,  ///< confirm
  };

  Keyboard() = default;
  ~Keyboard() = default;

  /**
   * Open the keyboard
   * @param text Text to edit (needs to stay valid while open, see SetTarget)
   * @param hint Hint shown if the text is empty
   * @param type Keyboard type
   * @param owner Id of the owner (InputText container)
   */
  void Open(std::string* text, const std::string& hint = "",
            Type type = Default, u32 owner = 0);
  /** Close (animated) */
  void Close(bool confirm);
  /** Update the target string address (if the users string moved) */
  void SetTarget(std::string* text) {
    if (pText) pText = text;
  }
  /** True while open or playing the close animation */
  bool IsOpen() const { return pText != nullptr; }
  u32 GetOwner() const { return pOwner; }
  State GetState() const { return pState; }
  /** Returns true once if the text got edited since the last call */
  bool ConsumeEdited() {
    bool r = pEdited;
    pEdited = false;
    return r;
  }

  void Update(IO& io);
  void Draw(IO& io, Li::Drawlist& l);

  /** Internal: Key of a layout (in 320x125 base units) */
  struct KeyDef {
    std::string k;
    float x, y, w, h;
    u8 op;
  };

 private:
  const KeyDef* pLayout(int& num) const;
  int pLayoutIdx() const;
  fvec4 pKeyRect(const KeyDef& k) const;
  void pCalcGeometry(IO& io);
  void pDoOp(int op, const char* key);
  void pMove(int dx, int dy);
  void pMoveSelector();
  void pInsert(const std::string& s);

  std::string* pText = nullptr;
  std::string pBackup;
  std::string pHint;
  Type pType = Default;
  State pState = None;
  u32 pOwner = 0;
  size_t pCursor = 0;  // byte offset in pText
  int pMode = 0;       // 0 = default, 1 = caps, 2 = shift
  int pSel = -1;       // gamepad selection (-1 = none)
  int pPressed = -1;   // touched key
  bool pClosing = false;
  bool pEdited = false;
  bool pStartedTextInput = false;
  bool pHidLocked = false;  ///< Hid locked by the keyboard (app gets no input)
  bool pSelInit = false;
  // Geometry
  float pScale = 1.f;
  fvec2 pPanelPos;
  fvec2 pPanelSize;
  // Animations
  Tween<float> pFly;
  Tween<fvec2> pSelPos;
  Tween<fvec2> pSelSize;
  // Cached label sizes at fontscale 1 (scaled linear)
  std::vector<fvec2> pLabelDim[4];
  Li::Font* pLabelFont = nullptr;
  Li::Drawlist pList;
};
}  // namespace UI7
}  // namespace PD
