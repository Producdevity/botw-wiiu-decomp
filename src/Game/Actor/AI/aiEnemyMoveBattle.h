// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyMoveBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<s32>> mLimitMoveTime_s{};
    gptr<const be<f32>> mMoveDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mLimitMoveTime_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyMoveBattle, mMoveDist_s, 0x54);
    }
};
BOTW_CHECK_SIZE(EnemyMoveBattle, 0x58);

} // namespace uking::ai
