// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwimEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x9c]{};
    gptr<const be<bool>> mIsAbleToLand_s{};
    u8 mPad_1[0x4]{};
    gptr<const be<f32>> mNearScaffoldDist_s{};
    gptr<const be<f32>> mClimbVmin_s{};
    gptr<const be<f32>> mClimbVmax_s{};
    gptr<const be<f32>> mClimbHmax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimEnemyFindPlayer, mIsAbleToLand_s, 0xbc);
        BOTW_CHECK_OFFSET(SwimEnemyFindPlayer, mNearScaffoldDist_s, 0xc4);
        BOTW_CHECK_OFFSET(SwimEnemyFindPlayer, mClimbVmin_s, 0xc8);
        BOTW_CHECK_OFFSET(SwimEnemyFindPlayer, mClimbVmax_s, 0xcc);
        BOTW_CHECK_OFFSET(SwimEnemyFindPlayer, mClimbHmax_s, 0xd0);
    }
};
BOTW_CHECK_SIZE(SwimEnemyFindPlayer, 0xd4);

} // namespace uking::ai
