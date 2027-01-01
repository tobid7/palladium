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

#include <pd/drivers/gfx.hpp>

namespace PD {
struct GfxMetalConfig {
  template <typename T>
  using VertexAlloc = std::allocator<T>;
  template <typename T>
  using IndexAlloc = std::allocator<T>;
};

struct GfxMetalCtx {
  void* Device = nullptr;   // id<MTLDevice>
  void* CmdBuf = nullptr;   // id<MTLCommandBuffer> of the current frame
  void* Encoder = nullptr;  // id<MTLRenderCommandEncoder> of the current frame
  u32 ColorFormat = 80;     // MTLPixelFormatBGRA8Unorm
  u32 DepthFormat = 0;      // MTLPixelFormatInvalid
  u32 StencilFormat = 0;    // MTLPixelFormatInvalid
  u32 SampleCount = 1;
};

class GfxMetal : public GfxDriverBase<GfxMetalConfig> {
 public:
  GfxMetal(GfxMetalCtx* ctx = nullptr) : GfxDriverBase("Metal"), pCtx(ctx) {}
  ~GfxMetal() {}

  void SysInit() override;
  void SysDeinit() override;
  void Submit(size_t count, size_t start) override;
  void BindTexture(TextureID id) override;
  void SysReset() override;
  Li::Texture LoadTexture(
      const std::vector<PD::u8>& pixels, int w, int h,
      TextureFormat type = TextureFormat::RGBA32,
      TextureFilter filter = TextureFilter::Linear) override;
  void DeleteTexture(const Li::Texture& tex) override;
  void UploadPools() override;
  void ClipRect() override;

 private:
  struct Impl;
  Impl* impl = nullptr;
  GfxMetalCtx* pCtx = nullptr;
};
}  // namespace PD
