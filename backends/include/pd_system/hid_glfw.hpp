#pragma once

#include <pd/drivers/hid.hpp>

typedef struct GLFWwindow GLFWwindow;
typedef struct GLFWgamepadstate GLFWgamepadstate;

namespace PD {
class HidGlfw : public HidDriver {
 public:
  HidGlfw(GLFWwindow* window);
  ~HidGlfw();

  void Deinit() override;

  void Update() override;
  void StartTextInput() override;
  void StopTextInput() override;

  struct Impl;

 private:
  void HandleAxisKey(GLFWgamepadstate s, int iK, int eA, bool negative);
  Impl* impl;
};
}  // namespace PD