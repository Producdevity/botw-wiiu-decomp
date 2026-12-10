// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowSkyShootMove : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xe4]{};
    gptr<const be<s32>> mInterval_s{};
    gptr<const be<f32>> mSkyShootDist_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<sead::Vector3f> mPosOffset_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowSkyShootMove, mInterval_s, 0xf4);
        BOTW_CHECK_OFFSET(ArrowSkyShootMove, mSkyShootDist_s, 0xf8);
        BOTW_CHECK_OFFSET(ArrowSkyShootMove, mTargetActor_d, 0xfc);
        BOTW_CHECK_OFFSET(ArrowSkyShootMove, mPosOffset_d, 0x100);
    }
};
BOTW_CHECK_SIZE(ArrowSkyShootMove, 0x104);

} // namespace uking::action
