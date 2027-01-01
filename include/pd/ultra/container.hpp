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

#include <pd/lithium/lithium.hpp>
#include <pd/ultra/canvas.hpp>
#include <pd/ultra/elems/element.hpp>

namespace PD {
namespace Ultra {
class Container {
 public:
  Container() {}
  Container(const PD::Li::Rect& r) : pRect(r) {}
  virtual ~Container() {}

  void Push(PD::Ultra::ElementBase& elem) {
    elem.SetParent(this);
    pElems.Push(&elem);
  }
  void Reset() { pElems.ResetFast(); }
  const PD::Li::Rect& GetRenderspace() const { return pRect; }

  void SetViewport(const PD::fvec2& vp) {
    pCanvas.SetViewport(vp);
    pRect = PD::fvec4(PD::fvec2(0), vp);
  }
  void SetBaseViewport(const PD::ivec2& vp) { pCanvas.SetVirtualViewport(vp); }

  const PD::fvec2 GetTopLeft() const { return pRect.TopLeft(); }
  const PD::fvec2 GetTopRight() const { return pRect.TopRight(); }
  const PD::fvec2 GetBotLeft() const { return pRect.BotLeft(); }
  const PD::fvec2 GetBotRight() const { return pRect.BotRight(); }
  const PD::fvec2 GetSize() const { return pRect.BotRight() - pRect.TopLeft(); }
  const PD::fvec2 GetPosition() const { return pRect.TopLeft(); }
  const Canvas& GetCanvas() const { return pCanvas; }

 protected:
  PD::Pool<PD::Ultra::ElementBase*>& GetElements() { return pElems; }

 private:
  PD::Li::Rect pRect;
  Canvas pCanvas;
  PD::Pool<PD::Ultra::ElementBase*> pElems;
};
}  // namespace Ultra
}  // namespace PD