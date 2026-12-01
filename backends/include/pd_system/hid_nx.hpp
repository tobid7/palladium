#pragma once

#include <pd/drivers/hid.hpp>

namespace PD {
class HidNX : public HidDriver {
 public:
  HidNX();
  ~HidNX();

  void Update() override;
  bool SystemKeyboard(std::string& text, const std::string& hint = "",
                      bool password = false) override;

 private:
  struct Impl;
  Impl* impl;
};
}  // namespace PD