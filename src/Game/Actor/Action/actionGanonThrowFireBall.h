// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonThrowFireBall : public ksys::act::ai::Action {
  public:
    static GanonThrowFireBall* construct(GanonThrowFireBall* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isFinished() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mInitVelocity_s{};
    gptr<const be<f32>> mFireBallScale_s{};
    gptr<const be<f32>> mBallAppearOffset_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mThrowPartsName_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mInitVelocity_s, 0x10);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mFireBallScale_s, 0x14);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mBallAppearOffset_s, 0x18);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mThrowPartsName_d, 0x24);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(GanonThrowFireBall, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(GanonThrowFireBall, 0x34);

} // namespace uking::action
