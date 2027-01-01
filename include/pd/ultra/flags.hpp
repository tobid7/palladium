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

#include <pd/common.hpp>

using UltraAlignment = PD::u32;
enum UltraAlignment_ {
  UltraAlignment_None = 0,
  UltraAlignment_Top = 1 << 0,
  UltraAlignment_Bot = 1 << 1,
  UltraAlignment_Left = 1 << 2,
  UltraAlignment_Right = 1 << 3,
  UltraAlignment_CenterVertical = 1 << 4,
  UltraAlignment_CenterHorizontal = 1 << 5,
  UltraAlignment_TopLeft = UltraAlignment_Top | UltraAlignment_Left,
  UltraAlignment_TopRight = UltraAlignment_Top | UltraAlignment_Right,
  UltraAlignment_BotLeft = UltraAlignment_Bot | UltraAlignment_Left,
  UltraAlignment_BotRight = UltraAlignment_Bot | UltraAlignment_Right,
  UltraAlignment_Center =
      UltraAlignment_CenterVertical | UltraAlignment_CenterHorizontal,
};