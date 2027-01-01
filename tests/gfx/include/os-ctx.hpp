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

#include <palladium>

enum class Driver {
  Unknown = 0,
  OpenGL2 = 1,
  OpenGL3 = 2,
  DirectX9 = 3,
  Citro3D = 4,
  Metal = 5,
};

namespace PD {
class OsCtx {
 public:
  OsCtx(Driver d) : pDriver(d) {}
  virtual ~OsCtx() {}

  virtual void Init() {}
  virtual void Deinit() {}
  virtual bool Mainloop() { return false; }
  virtual void ClearViewPort() {}
  virtual void SwapBuffers() {}
  virtual int GetScreenCount() { return 1; }
  virtual void DrawOnScreen(int s = 0) {}
  PD::fvec2 PositionTranslate(PD::fvec2 in) {
    return fvec2(in.x * pViewPort.x, in.y * pViewPort.y);
  }

  PD::fvec2 SizeTranslate(PD::fvec2 in) {
    return fvec2(in.x * pViewPort.y, in.y * pViewPort.y);
  }

  const PD::ivec2& GetViewport() const { return pViewPort; }

 protected:
  PD::ivec2 pViewPort;
  const Driver pDriver;
};
}  // namespace PD