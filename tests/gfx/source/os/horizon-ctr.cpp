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

#include <os/horizon-ctr.hpp>

#if defined(__3DS__)
#include <3ds.h>
#include <citro3d.h>
const u32 DisplayTransferFlags =
    (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) |
     GX_TRANSFER_RAW_COPY(0) | GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) |
     GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
     GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO));

#include <pdsystem>

namespace PD {
struct HorizonCtr::Impl {
  C3D_RenderTarget* Top = nullptr;
  C3D_RenderTarget* Bottom = nullptr;
  uint32_t* pSocBuf = nullptr;
  int CurrentScreen = 0;
};

void HorizonCtr::Init() {
  if (impl) return;
  impl = new Impl();
  impl->pSocBuf = (uint32_t*)std::aligned_alloc(0x1000, 0x100000);
  if (impl->pSocBuf) {
    Result ret = socInit(impl->pSocBuf, 0x100000);
    if (R_FAILED(ret)) {
      free(impl->pSocBuf);
      impl->pSocBuf = nullptr;
    }
  }
  link3dsStdio();
  romfsInit();
  osSetSpeedupEnable(true);
  gfxInitDefault();
  // consoleInit(GFX_BOTTOM, nullptr);
  C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
  impl->Top =
      C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
  impl->Bottom =
      C3D_RenderTargetCreate(240, 320, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
  C3D_RenderTargetSetOutput(impl->Top, GFX_TOP, GFX_LEFT, DisplayTransferFlags);
  C3D_RenderTargetSetOutput(impl->Bottom, GFX_BOTTOM, GFX_LEFT,
                            DisplayTransferFlags);
  PD::Gfx::UseDriver<PD::GfxCitro3D>();
  PD::Hid::UseDriver<PD::Hid3DS>();
}

void HorizonCtr::Deinit() {
  if (impl) {
    C3D_RenderTargetDelete(impl->Top);
    C3D_RenderTargetDelete(impl->Bottom);
    C3D_Fini();
    gfxExit();
    romfsExit();
    socExit();
    delete impl;
    impl = nullptr;
  }
}

bool HorizonCtr::Mainloop() {
  pViewPort = ivec2(400, 240);
  bool _kill = hidKeysUp() & KEY_START;
  C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
  impl->CurrentScreen = 0;
  return aptMainLoop() && !_kill;
}

void HorizonCtr::ClearViewPort() {
  C3D_RenderTargetClear(impl->CurrentScreen ? impl->Bottom : impl->Top,
                        C3D_CLEAR_ALL, PD::Color(25, 25, 25, 25), 0);
}

void HorizonCtr::DrawOnScreen(int s) {
  impl->CurrentScreen = s;
  if (s == 0) {
    C3D_FrameDrawOn(impl->Top);
    pViewPort = PD::ivec2(400, 240);
  } else if (s == 1) {
    C3D_FrameDrawOn(impl->Bottom);
    pViewPort = PD::ivec2(320, 240);
  }
  PD::Gfx::SetViewPort(pViewPort);
}

void HorizonCtr::SwapBuffers() { C3D_FrameEnd(0); }

}  // namespace PD
#endif