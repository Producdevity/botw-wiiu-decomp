// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaitNearTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mStartCloseDistOffset_s{};
    gptr<const be<f32>> mOutDistOffset_s{};
    gptr<const be<bool>> mIsCheckLineReachableForClose_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitNearTarget, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(WaitNearTarget, mBaseDist_s, 0x24);
        BOTW_CHECK_OFFSET(WaitNearTarget, mStartCloseDistOffset_s, 0x28);
        BOTW_CHECK_OFFSET(WaitNearTarget, mOutDistOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(WaitNearTarget, mIsCheckLineReachableForClose_s, 0x30);
        BOTW_CHECK_OFFSET(WaitNearTarget, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(WaitNearTarget, 0x38);

} // namespace uking::ai
