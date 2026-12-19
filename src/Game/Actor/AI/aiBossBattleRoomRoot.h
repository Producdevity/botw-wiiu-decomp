// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BossBattleRoomRoot : public ksys::act::ai::Ai {
  public:
    static BossBattleRoomRoot* construct(BossBattleRoomRoot* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRollKeepSecond_s, 0x20);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mNumTimesRoll_s, 0x24);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mTitleAngle_s, 0x28);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mRollAngle_s, 0x2c);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRotate_s, 0x30);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesReset_s, 0x34);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRoll_s, 0x38);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesDelayRoll_s, 0x3c);
        BOTW_CHECK_OFFSET(BossBattleRoomRoot, mFramesRollKeepFirst_s, 0x40);
    }
};
BOTW_CHECK_SIZE(BossBattleRoomRoot, 0x44);

} // namespace uking::ai
