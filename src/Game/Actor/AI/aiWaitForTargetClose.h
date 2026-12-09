// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaitForTargetClose : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRange_s{};
    gptr<const be<f32>> mFailRange_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitForTargetClose, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(WaitForTargetClose, mRange_s, 0x24);
        BOTW_CHECK_OFFSET(WaitForTargetClose, mFailRange_s, 0x28);
        BOTW_CHECK_OFFSET(WaitForTargetClose, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(WaitForTargetClose, 0x30);

} // namespace uking::ai
