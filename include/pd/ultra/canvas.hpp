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
#include <pd/lithium/lithium.hpp>
#include <pd/ultra/flags.hpp>

namespace PD {
namespace Ultra {
class PD_API Canvas {
 public:
  Canvas();
  Canvas(const PD::fvec2& size);
  ~Canvas();

  void SetVirtualViewport(const PD::fvec2& size);
  void SetViewport(const PD::fvec2& size);

  PD::fvec2 VTranslatePos(const PD::fvec2& p) const;
  PD::fvec2 VTranslateAlignPos(const PD::fvec2& pos, const PD::fvec2& size,
                               UltraAlignment align) const;
  PD::Li::Rect VTranslateObject(const PD::fvec2& pos, const PD::fvec2& size,
                                UltraAlignment align,
                                bool size_modified = false) const;
  PD::Li::Rect TranslateObject(const PD::fvec2& pos, const PD::fvec2& size,
                               UltraAlignment align,
                               bool size_modified = false) const;
  PD::fvec2 TranslatePos(const PD::fvec2& p) const;
  PD::fvec2 VTranslateSize(const PD::fvec2& s) const;
  PD::fvec2 TranslateSize(const PD::fvec2& s) const;
  float VTranslateFontscale(float f) const;
  float TranslateFontscale(float f) const;
  const PD::u32& GetRevision() const;

 private:
  PD::fvec2 pViewport;
  PD::fvec2 pVirtualViewPort;
  float pVfactor = 0.f;
  PD::fvec2 pVoff;
  PD::u32 pRev;  // revision
};
}  // namespace Ultra
}  // namespace PD