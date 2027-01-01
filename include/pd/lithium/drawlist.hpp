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

#include <pd/lithium/command.hpp>
#include <pd/lithium/font.hpp>
#include <pd/lithium/texture.hpp>

using LiPathRectFlags = PD::u32;

enum LiPathRectFlags_ : PD::u32 {
  LiPathRectFlags_None = 0,
  LiPathRectFlags_KeepTopLeft = 1 << 0,
  LiPathRectFlags_KeepTopRight = 1 << 1,
  LiPathRectFlags_KeepBotRight = 1 << 2,
  LiPathRectFlags_KeepBotLeft = 1 << 3,
  LiPathRectFlags_KeepTop =
      LiPathRectFlags_KeepTopLeft | LiPathRectFlags_KeepTopRight,
  LiPathRectFlags_KeepBot =
      LiPathRectFlags_KeepBotLeft | LiPathRectFlags_KeepBotRight,
  LiPathRectFlags_KeepLeft =
      LiPathRectFlags_KeepTopLeft | LiPathRectFlags_KeepBotLeft,
  LiPathRectFlags_KeepRight =
      LiPathRectFlags_KeepTopRight | LiPathRectFlags_KeepBotRight,
};

using LiDrawFlags = PD::u32;
enum LiDrawFlags_ : PD::u32 {
  LiDrawFlags_None = 0,
  LiDrawFlags_Close = 1 << 0,
  LiDrawFlags_AA = 1 << 1,
};

namespace PD {
namespace Li {
class PD_API Drawlist {
 public:
  Drawlist();
  ~Drawlist();

  /** Baisc */

  void Merge(Drawlist& other);
  void Copy(Drawlist& other);
  void Optimize();
  void Clear();
  void SetLayer(int layer) { pCurrentLayer = layer; }
  void LayerUp() { pCurrentLayer++; }
  void LayerDown() { pCurrentLayer--; }
  int GetLayer() const { return pCurrentLayer; }

  size_t GetNumVertices() const {
    size_t count = 0;
    for (const auto& cmd : pCommands) count += cmd.VertexCount;
    return count;
  }

  size_t GetNumIndices() const {
    size_t count = 0;
    for (const auto& cmd : pCommands) count += cmd.IndexCount;
    return count;
  }

  /** Command Allocation */
  Command& NewCommand();
  bool HasCommands() { return pCommands.size() > 0; }
  Command& GetLastCommand() { return pCommands[pCommands.size() - 1]; }

  /** Path API */
  void PathAdd(const fvec2& point) { pPath.Push(point); }
  void PathAdd(float x, float y) { pPath.Push(fvec2(x, y)); }
  void PathClear() { pPath.Reset(); }
  /**
   * @brief Reserve memory for the next PathAdd uses
   * @note As path will autoexpant and keep the size this func is
   *       only for special use cases
   */
  void PathReserve(size_t num) { pPath.ExpandIf(num); }
  void PathStroke(const PD::Color& color, int t = 1,
                  LiDrawFlags flags = LiDrawFlags_None);
  void PathFill(const PD::Color& color, LiDrawFlags flags = LiDrawFlags_None);
  void PathFillGradient(const PD::Color& a, const PD::Color& b,
                        float rad = 0.f);
  void PathArcToN(const fvec2& c, float r, float amin, float amax, int s);
  void PathFastArcToN(const fvec2& c, float r, float amin, float amax, int s);
  void PathRect(const fvec2& tl, const fvec2& br, float r = 0.f);
  void PathRectEx(const fvec2& tl, const fvec2& br, float r = 0.f,
                  LiPathRectFlags flags = LiPathRectFlags_None);

  /** Texture Handling */
  void BindTexture(const Texture& tex);
  void UnbindTexture() { pCurrentTexture = Texture(); }

  /** Font Handling */
  void SetFont(Font* font) { pFont = font; }
  void SetFontscale(float fontscale = 1.f) { pFontScale = fontscale; }
  const float& GetFontScale() const { return pFontScale; }

  /** Data geters */
  const Pool<Command>& Data() const { return pCommands; }
  operator const Pool<Command>&() const { return pCommands; }

  /** Drawing functions */
  void DrawRect(const fvec2& pos, const fvec2& size, const PD::Color& color,
                int t = 1, LiDrawFlags flags = LiDrawFlags_None);
  void DrawRectFilled(const fvec2& pos, const fvec2& size,
                      const PD::Color& color,
                      LiDrawFlags flags = LiDrawFlags_None);
  void DrawRectFilledMultiColor(const fvec2& pos, const fvec2& size,
                                const PD::Color& tl, const PD::Color& tr,
                                const PD::Color& br, const PD::Color& bl);
  void DrawTriangle(const fvec2& a, const fvec2& b, const fvec2& c,
                    const PD::Color& color, int t = 1,
                    LiDrawFlags flags = LiDrawFlags_None);
  void DrawTriangleFilled(const fvec2& a, const fvec2& b, const fvec2& c,
                          const PD::Color& color,
                          LiDrawFlags flags = LiDrawFlags_None);
  void DrawCircle(const fvec2& center, float rad, const PD::Color& color,
                  int num_segments, int t = 1,
                  LiDrawFlags flags = LiDrawFlags_None);
  void DrawCircleFilled(const fvec2& center, float rad, const PD::Color& color,
                        int num_segments, LiDrawFlags flags = LiDrawFlags_None);
  void DrawText(const fvec2& p, const char* text, const PD::Color& color);
  void DrawTextEx(const fvec2& p, const char* text, const PD::Color& color,
                  LiTextFlags flags, const fvec2& box = fvec2(0.f));
  void DrawLine(const fvec2& a, const fvec2& b, const PD::Color& color,
                int thickness = 1, LiDrawFlags flags = LiDrawFlags_None);

  void DrawPolyLine(const Pool<fvec2>& points, const PD::Color& color,
                    LiDrawFlags flags = LiDrawFlags_None, int t = 1);
  void DrawConvexPolyFilled(const Pool<fvec2>& points, const PD::Color& color,
                            LiDrawFlags flags = LiDrawFlags_None);
  void DrawConvexPolyFilled(const Pool<fvec2>& points, const PD::Color& a,
                            const PD::Color b, float rad = 0.f);

  void PrimQuad(Command& cmd, const Rect& quad, const Rect& uv,
                const PD::Color& color);
  void PrimTriangle(Command& cmd, const fvec2& a, const fvec2& b,
                    const fvec2& c, const PD::Color& color);

  void PushClipRect(const fvec4& r, bool intersect = true) {
    if (!intersect || pClipRects.empty()) {
      pClipRects.push_back(r);
      return;
    }
    const fvec4& c = pClipRects.back();
    float x0 = std::max(r.x, c.x);
    float y0 = std::max(r.y, c.y);
    float x1 = std::min(r.x + r.z, c.x + c.z);
    float y1 = std::min(r.y + r.w, c.y + c.w);
    pClipRects.push_back(
        fvec4(x0, y0, std::max(x1 - x0, 0.f), std::max(y1 - y0, 0.f)));
  }
  void PopClipRect() {
    if (!pClipRects.empty()) pClipRects.pop_back();
  }
  bool HasClipRect() { return !pClipRects.empty(); }

  // Expose Textbound funcs
  fvec2 GetTextBounds(const char* text);

 private:
  Texture pCurrentTexture;
  int pCurrentLayer = 0;
  Pool<Command> pCommands;
  Pool<fvec2> pPath;
  std::vector<fvec2> pTmp;
  std::vector<fvec4> pClipRects;
  Font* pFont = nullptr;
  float pFontScale = 1.f;
};
}  // namespace Li
}  // namespace PD