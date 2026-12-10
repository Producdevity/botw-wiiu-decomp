// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonCannonBallAutoDelete : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTriggerVelocityKeepTime_s{};
    gptr<const be<f32>> mTriggerVelocity_s{};
    be<f32> mKeepTime{};
    be<f32> mKeepTimer{};
    be<f32> mDeleteTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonCannonBallAutoDelete, mTriggerVelocityKeepTime_s, 0x20);
        BOTW_CHECK_OFFSET(DungeonCannonBallAutoDelete, mTriggerVelocity_s, 0x24);
        BOTW_CHECK_OFFSET(DungeonCannonBallAutoDelete, mKeepTime, 0x28);
        BOTW_CHECK_OFFSET(DungeonCannonBallAutoDelete, mKeepTimer, 0x2c);
        BOTW_CHECK_OFFSET(DungeonCannonBallAutoDelete, mDeleteTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(DungeonCannonBallAutoDelete, 0x34);

} // namespace uking::ai
