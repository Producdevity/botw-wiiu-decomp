// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRideArrowReload : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mRotRatio_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideArrowReload, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRideArrowReload, mRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseRideArrowReload, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRideArrowReload, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseRideArrowReload, 0x2c);

} // namespace uking::action
