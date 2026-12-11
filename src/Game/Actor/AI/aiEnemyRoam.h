// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mSearchPer_s{};
    gptr<const be<f32>> mTerritoryRadius_s{};
    gptr<const be<f32>> mTerritoryRadiusRnd_s{};
    gptr<const be<f32>> mMinMoveDist_s{};
    gptr<sead::Vector3f> mCentralPos_d{};
    be<u8> mMoveFailed{};
    u8 mPad35[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRoam, mSearchPer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyRoam, mTerritoryRadius_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRoam, mTerritoryRadiusRnd_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRoam, mMinMoveDist_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRoam, mCentralPos_d, 0x30);
        BOTW_CHECK_OFFSET(EnemyRoam, mMoveFailed, 0x34);
    }
};
BOTW_CHECK_SIZE(EnemyRoam, 0x38);

} // namespace uking::ai
