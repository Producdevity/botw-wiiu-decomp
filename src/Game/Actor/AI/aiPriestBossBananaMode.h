// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossBananaMode : public ksys::act::ai::Ai {
  public:
    static PriestBossBananaMode* construct(PriestBossBananaMode* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    u8 mMsgHandler24[0x1c]{};
    u8 mSenderId40[0x10]{};
    gptr<const be<s32>> mHealAmount_s{};
    gptr<const be<f32>> mTimeUpFrames_s{};
    gptr<be<bool>> mReturnFromBananaMode_a{};
    be<f32> mTimer5c{};
    be<f32> mTimer60{};
    be<f32> mTimer64{};
    sead::Vector3f mTargetPos68{};
    be<u16> mFlags74{};
    u8 mPad76[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mMsgHandler24, 0x24);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mSenderId40, 0x40);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mHealAmount_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTimeUpFrames_s, 0x54);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mReturnFromBananaMode_a, 0x58);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTimer5c, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTimer60, 0x60);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTimer64, 0x64);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mTargetPos68, 0x68);
        BOTW_CHECK_OFFSET(PriestBossBananaMode, mFlags74, 0x74);
    }
};
BOTW_CHECK_SIZE(PriestBossBananaMode, 0x78);

} // namespace uking::ai
