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

#include <pd/core/vec.hpp>

namespace PD {
namespace Li {
class Vertex {
 public:
  Vertex() {}
  Vertex(const fvec2& pos, const fvec2& uv, u32 color)
      : pos(pos), uv(uv), color(color) {}
  Vertex(float x, float y, float u, float v, u32 color)
      : pos(x, y), uv(u, v), color(color) {}
  ~Vertex() {}

  void Reset() {
    pos = fvec2(0.f);
    uv = fvec2(0.f);
    color = 0x00000000;
  }

  fvec2 pos;
  fvec2 uv;
  u32 color = 0x00000000;
};
}  // namespace Li
}  // namespace PD