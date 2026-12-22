// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwimEnemyRoam : public ksys::act::ai::Ai {
  public:
    static SwimEnemyRoam* construct(SwimEnemyRoam* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mRoamRadius_s{};
    gptr<const be<f32>> mRoamRatio_s{};
    gptr<const be<f32>> mRoamXRadius_s{};
    gptr<const be<f32>> mRoamZRadius_s{};
    BOTW_PAD(0x30, 0x58);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimEnemyRoam, mRoamRadius_s, 0x20);
        BOTW_CHECK_OFFSET(SwimEnemyRoam, mRoamRatio_s, 0x24);
        BOTW_CHECK_OFFSET(SwimEnemyRoam, mRoamXRadius_s, 0x28);
        BOTW_CHECK_OFFSET(SwimEnemyRoam, mRoamZRadius_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(SwimEnemyRoam, 0x88);

} // namespace uking::ai
