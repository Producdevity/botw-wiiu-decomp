// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GrabAndShoot : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mGrabIdx_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mShootSpeed_s{};
    gptr<const be<f32>> mShootAng_s{};
    gptr<const sead::Vector3f> mBlurMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GrabAndShoot, mGrabIdx_s, 0x10);
        BOTW_CHECK_OFFSET(GrabAndShoot, mRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(GrabAndShoot, mShootSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(GrabAndShoot, mShootAng_s, 0x1c);
        BOTW_CHECK_OFFSET(GrabAndShoot, mBlurMax_s, 0x20);
        BOTW_CHECK_OFFSET(GrabAndShoot, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(GrabAndShoot, 0x28);

} // namespace uking::action
