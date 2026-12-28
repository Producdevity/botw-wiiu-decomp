// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordThrowElectricBall : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x44);
    gptr<const sead::Vector3f> mBaseTargetPos{};
    BOTW_PAD(0x58, 0x10);
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const sead::Vector3f> mMoveOffset_s{};
    sead::Vector3f mTargetPos{};
    be<f32> mTimer{};
    u8 mSubHelper[0x24]{};
    u8 mEffectName1[0x2c]{};
    u8 mEffectName2[0x2c]{};
    u8 mEffectName3[0x2c]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mBaseTargetPos, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mMoveSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mMoveOffset_s, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mTargetPos, 0x70);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mTimer, 0x7c);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mSubHelper, 0x80);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mEffectName1, 0xa4);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mEffectName2, 0xd0);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mEffectName3, 0xfc);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordThrowElectricBall, 0x128);

} // namespace uking::action
