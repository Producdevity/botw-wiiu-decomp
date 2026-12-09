// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyMoveToGround : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mRetryTime_s{};
    gptr<const be<f32>> mAreaThreshold_s{};
    gptr<const be<f32>> mSearchRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mRetryTime_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mAreaThreshold_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyMoveToGround, mSearchRadius_s, 0x28);
    }
};
BOTW_CHECK_SIZE(EnemyMoveToGround, 0x2c);

} // namespace uking::ai
