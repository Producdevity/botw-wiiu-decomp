// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ViewWaitWithFaceView : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x20]{};
};
BOTW_CHECK_SIZE(ViewWaitWithFaceView, 0x40);

} // namespace uking::ai
