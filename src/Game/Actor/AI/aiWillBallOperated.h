// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallOperated : public ksys::act::ai::Ai {
  public:
    static WillBallOperated* construct(WillBallOperated* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mWarpDist_s{};
    gptr<const be<f32>> mAttakedChangeDist_s{};
    gptr<const be<bool>> mIsAttackedTimeAffect_s{};
    gptr<be<s32>> mWaitTime_d{};
    gptr<be<s32>> mCommand_d{};
    gptr<sead::Vector3f> mBasePos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<f32> mTimer3c{};
    u8 mReceiver40[0x1c]{};
    be<u8> mFlag5c{};
    BOTW_PAD(0x5d, 0x43);
    be<s32> mIntA0{};
    be<s32> mStateA4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallOperated, mWarpDist_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallOperated, mAttakedChangeDist_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallOperated, mIsAttackedTimeAffect_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallOperated, mWaitTime_d, 0x2c);
        BOTW_CHECK_OFFSET(WillBallOperated, mCommand_d, 0x30);
        BOTW_CHECK_OFFSET(WillBallOperated, mBasePos_d, 0x34);
        BOTW_CHECK_OFFSET(WillBallOperated, mTargetActor_d, 0x38);
        BOTW_CHECK_OFFSET(WillBallOperated, mTimer3c, 0x3c);
        BOTW_CHECK_OFFSET(WillBallOperated, mReceiver40, 0x40);
        BOTW_CHECK_OFFSET(WillBallOperated, mFlag5c, 0x5c);
        BOTW_CHECK_OFFSET(WillBallOperated, mIntA0, 0xa0);
        BOTW_CHECK_OFFSET(WillBallOperated, mStateA4, 0xa4);
    }
};
BOTW_CHECK_SIZE(WillBallOperated, 0xa8);

} // namespace uking::ai
