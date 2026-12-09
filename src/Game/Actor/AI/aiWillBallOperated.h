// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallOperated : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mWarpDist_s{};
    gptr<const be<f32>> mAttakedChangeDist_s{};
    gptr<const be<bool>> mIsAttackedTimeAffect_s{};
    gptr<be<s32>> mWaitTime_d{};
    gptr<be<s32>> mCommand_d{};
    gptr<sead::Vector3f> mBasePos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallOperated, mWarpDist_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallOperated, mAttakedChangeDist_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallOperated, mIsAttackedTimeAffect_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallOperated, mWaitTime_d, 0x2c);
        BOTW_CHECK_OFFSET(WillBallOperated, mCommand_d, 0x30);
        BOTW_CHECK_OFFSET(WillBallOperated, mBasePos_d, 0x34);
        BOTW_CHECK_OFFSET(WillBallOperated, mTargetActor_d, 0x38);
    }
};
BOTW_CHECK_SIZE(WillBallOperated, 0x3c);

} // namespace uking::ai
