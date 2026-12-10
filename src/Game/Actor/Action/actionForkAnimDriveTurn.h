// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAnimDriveTurn : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xc);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkAnimDriveTurn, mTargetPos_d, 0x1c); }
};
BOTW_CHECK_SIZE(ForkAnimDriveTurn, 0x20);

} // namespace uking::action
