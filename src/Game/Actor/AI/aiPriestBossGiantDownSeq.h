// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantDownSeq : public ksys::act::ai::Ai {
  public:
    static PriestBossGiantDownSeq* construct(PriestBossGiantDownSeq* self, const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<bool>> mRecoverIfAlreadyDown_s{};
    gptr<const be<bool>> mIsUseRecover_s{};
    sead::SafeString mHitGroundASName_s{};
    gptr<be<f32>> mKeepDistFromGround_a{};
    gptr<be<bool>> mIsActive_a{};
    gptr<be<bool>> mIsArrivedAtDestination_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};
    u8 mSub44[0x69]{};
    be<u8> mAckFlagAd{};
    u8 mPadAe[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mRecoverIfAlreadyDown_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mIsUseRecover_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mHitGroundASName_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mKeepDistFromGround_a, 0x34);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mIsActive_a, 0x38);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mIsArrivedAtDestination_a, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mDestinationPos_a, 0x40);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mSub44, 0x44);
        BOTW_CHECK_OFFSET(PriestBossGiantDownSeq, mAckFlagAd, 0xad);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantDownSeq, 0xb0);

} // namespace uking::ai
