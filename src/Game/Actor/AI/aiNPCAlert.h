// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCAlert : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mMinReactionTime_s{};
    gptr<const be<f32>> mReleaseDist_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<bool>> mIsTimeOver_d{};
    gptr<be<bool>> mIsSitting_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTerrorEmitter_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAlert, mMinReactionTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCAlert, mReleaseDist_s, 0x24);
        BOTW_CHECK_OFFSET(NPCAlert, mTerrorLevel_d, 0x28);
        BOTW_CHECK_OFFSET(NPCAlert, mIsTimeOver_d, 0x2c);
        BOTW_CHECK_OFFSET(NPCAlert, mIsSitting_d, 0x30);
        BOTW_CHECK_OFFSET(NPCAlert, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(NPCAlert, mTerrorEmitter_d, 0x38);
    }
};
BOTW_CHECK_SIZE(NPCAlert, 0x3c);

} // namespace uking::ai
