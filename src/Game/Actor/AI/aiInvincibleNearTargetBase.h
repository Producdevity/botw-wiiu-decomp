// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InvincibleNearTargetBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mGuardStartDist_s{};
    gptr<const be<f32>> mGuardEndDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InvincibleNearTargetBase, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(InvincibleNearTargetBase, mBaseDist_s, 0x24);
        BOTW_CHECK_OFFSET(InvincibleNearTargetBase, mGuardStartDist_s, 0x28);
        BOTW_CHECK_OFFSET(InvincibleNearTargetBase, mGuardEndDist_s, 0x2c);
        BOTW_CHECK_OFFSET(InvincibleNearTargetBase, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(InvincibleNearTargetBase, 0x34);

} // namespace uking::ai
