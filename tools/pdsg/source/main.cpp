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

#include <format>
#include <fstream>
#include <iostream>
#include <spirv-helper.hpp>
#include <sstream>

template <typename... Args>
void FmtPrint(std::format_string<Args...> fmt, Args&&... args) {
  std::cout << std::format(fmt, std::forward<Args>(args)...);
}

std::string LoadFile(const std::string& path) {
  std::stringstream s;
  std::ifstream f(path);
  s << f.rdbuf();
  return s.str();
}

int main(int argc, char** argv) {
  if (argc != 4) return 0;
  SpirvHelper::Stage mode = SpirvHelper::Stage::Vertex;
  if (std::string(argv[3]) == "vertex") {
    mode = SpirvHelper::Stage::Vertex;
  } else if (std::string(argv[3]) == "fragment") {
    mode = SpirvHelper::Stage::Fragment;
  } else if (std::string(argv[3]) == "geometry") {
    mode = SpirvHelper::Stage::Geometry;
  }
  FmtPrint("ProcessingMode: {}\n", (int)mode);
  FmtPrint("Loading {}\n", argv[1]);
  std::string shader = LoadFile(argv[1]);
  FmtPrint("Generating SPIRV...\n");
  auto res = SpirvHelper::GLSL2SPV(mode, shader.c_str());
  FmtPrint("Result size: {}\n", res.size());
  std::ofstream ff(argv[2]);
  FmtPrint("Writing into {}", argv[2]);
  ff << "#pragma once\n\n#include <cinttypes>\n\n// clang-format off\nconst "
        "unsigned int pShader[] "
        "= { ";
  for (auto& it : res) {
    ff << std::format("0x{:X}, ", it);
  }
  ff << "};\n// clang-format on\n";
  return 0;
}