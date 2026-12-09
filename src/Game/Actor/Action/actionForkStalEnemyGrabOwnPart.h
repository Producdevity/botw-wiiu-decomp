// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStalEnemyGrabOwnPart : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    sead::SafeString mBoneName_s{};
    gptr<be<s32>> mPartIndex_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStalEnemyGrabOwnPart, mSeqBank_s, 0x10);
        BOTW_CHECK_OFFSET(ForkStalEnemyGrabOwnPart, mTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(ForkStalEnemyGrabOwnPart, mBoneName_s, 0x18);
        BOTW_CHECK_OFFSET(ForkStalEnemyGrabOwnPart, mPartIndex_d, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkStalEnemyGrabOwnPart, 0x24);

} // namespace uking::action
