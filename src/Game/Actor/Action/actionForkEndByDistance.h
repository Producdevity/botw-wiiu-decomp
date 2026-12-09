// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEndByDistance : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mEndMode_s{};
    gptr<const be<f32>> mEndDist_s{};
    gptr<const be<bool>> mIsOnlyXZ_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEndByDistance, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ForkEndByDistance, mEndMode_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkEndByDistance, mEndDist_s, 0x20);
        BOTW_CHECK_OFFSET(ForkEndByDistance, mIsOnlyXZ_s, 0x24);
        BOTW_CHECK_OFFSET(ForkEndByDistance, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkEndByDistance, 0x2c);

} // namespace uking::action
