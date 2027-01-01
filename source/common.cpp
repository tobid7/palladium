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

#include <iostream>
#include <pd/common.hpp>

namespace PD {
static bool __colored = true;
constexpr const char* pColorNo = "\033[0m";
constexpr const char* pColorYellow = "\033[33m";
constexpr const char* pColorRed = "\033[31m";
static LogLevel pFilter = LogLevel::Info;

PD_API bool LogIsColored() { return __colored; }
PD_API void LogSetColored(bool v) { __colored = v; }

PD_API void LogFilter(LogLevel lvl) { pFilter = lvl; }

PD_API void Log(const std::string& txt, LogLevel lvl) {
  if ((int)lvl < (int)pFilter) return;
  const char* clr = pColorNo;
  const char* plvl = "INFO";
  switch (lvl) {
    case PD::LogLevel::None:
    case PD::LogLevel::Info:
      clr = pColorNo;
      plvl = "INFO";
      break;
    case PD::LogLevel::Warning:
      clr = pColorYellow;
      plvl = "WARNING";
      break;
    case PD::LogLevel::Error:
      clr = pColorRed;
      plvl = "ERROR";
      break;
  }

  if (__colored)
    std::cout << clr << "[PD][" << plvl << "] " << txt << pColorNo << std::endl;
  else
    std::cout << "[PD][" << plvl << "] " << txt << std::endl;
}
}  // namespace PD