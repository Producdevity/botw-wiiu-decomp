// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ConditionMoveActionSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mCheckLineReachable_s{};
    gptr<be<f32>> mDistanceKept_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ConditionMoveActionSelect, mCheckLineReachable_s, 0x20);
        BOTW_CHECK_OFFSET(ConditionMoveActionSelect, mDistanceKept_d, 0x24);
        BOTW_CHECK_OFFSET(ConditionMoveActionSelect, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(ConditionMoveActionSelect, mTargetActor_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(ConditionMoveActionSelect, 0x30);

} // namespace uking::ai
