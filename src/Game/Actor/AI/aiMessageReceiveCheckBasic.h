// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class MessageReceiveCheckBasic : public ksys::act::ai::Ai {
  public:
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
};
BOTW_CHECK_SIZE(MessageReceiveCheckBasic, 0x24);

} // namespace uking::ai
