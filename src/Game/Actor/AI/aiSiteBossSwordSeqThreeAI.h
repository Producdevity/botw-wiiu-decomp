// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSwordSeqThreeAI : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<bool>> mIsSkipLastAction_s{};
    gptr<be<bool>> mIsResetEndTime_d{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};
    gptr<be<bool>> mIsNoCharge_d{};
    gptr<be<bool>> mIsRestart_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mOldTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mIsSkipLastAction_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mIsResetEndTime_d, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mIsAttackPatternFixed_d, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mIsNoCharge_d, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mIsRestart_d, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordSeqThreeAI, mOldTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordSeqThreeAI, 0x3c);

} // namespace uking::ai
