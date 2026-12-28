// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/linkHandle.h"

namespace uking::ai {

class BossBattleRoomRoot : public ksys::act::ai::Ai {
  public:
    static BossBattleRoomRoot* construct(BossBattleRoomRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<s32>> mFramesRollKeepSecond_s{};
    gptr<const be<s32>> mNumTimesRoll_s{};
    gptr<const be<f32>> mTitleAngle_s{};
    gptr<const be<f32>> mRollAngle_s{};
    gptr<const be<f32>> mFramesRotate_s{};
    gptr<const be<f32>> mFramesReset_s{};
    gptr<const be<f32>> mFramesRoll_s{};
    gptr<const be<f32>> mFramesDelayRoll_s{};
    gptr<const be<f32>> mFramesRollKeepFirst_s{};
    u8 mPad44[0xb4]{};
    uking::actor::MessageReceiver mMessage{};
    u8 mPad11c[0x60]{};
    gptr<void> mMainBody{};
    gptr<void> mBody{};
    gptr<void> mBattleArea{};
    uking::actor::LinkHandle mSound{};
    u8 mIsFirstCalc{};
    u8 mPad191[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mIsFirstCalc, 0x190);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mBattleArea, 0x184);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mMainBody, 0x17c);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mMessage, 0xf8);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRollKeepSecond_s, 0x20);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mNumTimesRoll_s, 0x24);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mTitleAngle_s, 0x28);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mRollAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRotate_s, 0x30);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesReset_s, 0x34);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRoll_s, 0x38);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesDelayRoll_s, 0x3c);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRollKeepFirst_s, 0x40);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mBody, 0x180);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mSound, 0x188);
    }
};
BOTW_CHECK_SIZE(BossBattleRoomRoot, 0x194);

} // namespace uking::ai
