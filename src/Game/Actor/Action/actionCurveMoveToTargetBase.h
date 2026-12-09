// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CurveMoveToTargetBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxHeight_s{};
    gptr<const be<f32>> mTimeScale_s{};
    gptr<const be<bool>> mIsDebugDrawTargetPos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CurveMoveToTargetBase, mMaxHeight_s, 0x10);
        BOTW_CHECK_OFFSET(CurveMoveToTargetBase, mTimeScale_s, 0x14);
        BOTW_CHECK_OFFSET(CurveMoveToTargetBase, mIsDebugDrawTargetPos_s, 0x18);
    }
};
BOTW_CHECK_SIZE(CurveMoveToTargetBase, 0x1c);

} // namespace uking::action
