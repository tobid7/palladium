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

#include <pd/lithium/formatters.hpp>
#include <pd/ultra/layout.hpp>

namespace PD {
namespace Ultra {
PD_API void Layout::Render(PD::Li::Drawlist& list) {
  float fc = list.GetFontScale();
  list.SetFontscale(GetCanvas().VTranslateFontscale(fc));
  for (auto& it : GetElements()) {
    it->SetFontIfNull(*pFont);
    it->Update();
    it->Draw(list);
  }
  list.DrawText(PD::fvec2(5, GetBotLeft().y - 40),
                std::format("Lyt: [{}]", GetRenderspace()).c_str(), 0xffff00ff);
  list.SetFontscale(fc);
}
}  // namespace Ultra
}  // namespace PD