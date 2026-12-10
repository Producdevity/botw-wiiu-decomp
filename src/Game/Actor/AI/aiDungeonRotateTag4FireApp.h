// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DungeonRotateTag4FireApp : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotDeg_s{};
    be<f32> mCurrentAngle{};
    be<s32> mRotState{};
    be<s32> mRotStep{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTag4FireApp, mRotDeg_s, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateTag4FireApp, mCurrentAngle, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateTag4FireApp, mRotState, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateTag4FireApp, mRotStep, 0x2c);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTag4FireApp, 0x30);

} // namespace uking::ai
