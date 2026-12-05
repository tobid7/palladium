#pragma once

#include <pd/common.hpp>
#include <pd/drivers/gfx.hpp>

namespace PD {
namespace GL {
u32 CreateShaderProgram(const char* vert, const char* frag);
void BuildDeviceInfo(PD::GfxDeviceInfo& info);
}  // namespace GL
}  // namespace PD