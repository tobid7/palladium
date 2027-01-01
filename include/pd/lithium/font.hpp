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

#include <pd/lithium/texture.hpp>

using LiTextFlags = PD::u32;
enum LiTextFlags_ : PD::u32 {
  LiTextFlags_None = 0,             ///< Do nothing
  LiTextFlags_AlignRight = 1 << 0,  ///< Align Right of position
  LiTextFlags_AlignMid = 1 << 1,    ///< Align in the middle of pos and box
  LiTextFlags_Shaddow = 1 << 2,     ///< Draws the text twice to create shaddow
  LiTextFlags_Wrap = 1 << 3,        ///< Wrap Text: May be runs better with TMS
  LiTextFlags_Short = 1 << 4,       ///< Short Text: May be runs better with TMS
  LiTextFlags_Scroll = 1 << 5,      ///< Not implemented [scoll text if to long]
  LiTextFlags_NoOOS = 1 << 6,       ///< No Out of Screen Rendering
};

using LiFontFlags = PD::u32;
enum LiFontFlags_ : PD::u32 {
  LiFontFlags_None = 0,            ///< Not special (bitmap font)
  LiFontFlags_SDF = 1 << 0,        ///< SDF Texture (and mode)
  LiFontFlags_Monospace = 1 << 1,  ///< Monospace Rendering
};

namespace PD {
namespace Li {
class Drawlist;
class PD_API Font {
 public:
  struct Codepoint {
    u32 pCodepoint = 0;
    fvec4 SimpleUV;
    size_t Tex = 0;
    fvec2 Size;
    fvec2 Offset;
    // float Offset = 0.f;
    float AdvanceX = 0.f;
    bool pInvalid = false;
  };
  Font() {}
  ~Font() {}

  bool IsMonospace() { return pFlags & LiFontFlags_Monospace; }
  bool IsSDF() { return pFlags & LiFontFlags_SDF; }

  /**
   * Load a TTF File
   * @param path Path to the TTF file
   * @param px_height Pixelheight of the codepoints (limit by 64)
   */
  void LoadTTF(const std::string& path, int px_height = 32,
               LiFontFlags flags = LiFontFlags_None);
  /**
   * Load a TTF File from Memory
   * @param data File data
   * @param px_height Pixelheight of the codepoints (limit by 64)
   */
  void LoadTTF(const std::vector<u8>& data, int px_height = 32,
               LiFontFlags flags = LiFontFlags_None);
  /**
   * Getter for Codepoint reference
   * @return codepoint dataholder reference
   */
  Codepoint& GetCodepoint(u32 c);

  /**
   * Get Text Bounding Box
   */
  fvec2 GetTextBounds(const char* text, float scale);
  /**
   * Extended Draw Text Function that vreates a Command List
   */
  void CmdTextEx(Drawlist& dl, const fvec2& pos, u32 color, float scale,
                 const char* text, LiTextFlags flags = 0, const fvec2& box = 0);

  /**
   * Cleanup Font and unload Textures
   */
  void Delete();

  /**
   * Garbage collection for TextMapSystem
   */
  void CleanupTMS();
  /**
   * Utility function to create a font atlas
   * During TTF loading (Internal and should not be called)
   */
  void BakeAndPush(bool final, std::vector<u8>& font_tex, int texszs);
  std::string pWrapText(const std::string& txt, float scale,
                        const PD::fvec2& max, PD::fvec2& dim);
  std::string pShortText(const std::string& txt, float scale,
                         const PD::fvec2& max, PD::fvec2& dim);

  /** Data Section */
  int PixelHeight = 0;
  int DefaultPixelHeight = 32;
  std::vector<TextureID> Textures;
  /**
   * 32Bit Codepoint Dataholder reference map
   * **Now using unordered map**
   */
  std::unordered_map<u32, Codepoint> CodeMap;
  /** need some performance tweaks */
  std::array<Codepoint, 128> pAsciiCache;
  /** TMS */
  struct TMELEM {
    PD::u32 ID;
    PD::fvec2 Size;
    std::string Text;
    u64 TimeStamp;
  };
  std::unordered_map<u32, TMELEM> pTMS;

 private:
  size_t pCurrentTex = 0;
  LiFontFlags pFlags = 0;
};
}  // namespace Li
}  // namespace PD