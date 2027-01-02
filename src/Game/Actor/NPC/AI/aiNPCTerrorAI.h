// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCTerrorAI : public ksys::act::ai::Ai {
  public:
    void enter_();
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTerrorEndTime_s{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<f32>> mTerrorLevel_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<be<bool>> mIsTimeOver_d{};
    gptr<be<bool>> mIsNeedUnEquipWeapon_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<ksys::act::BaseProcLink> mTerrorEmitter_d{};
    sead::Vector3f mVec44{};
    be<u32> mTerrorState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTerrorEndTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTerrorLayer_d, 0x24);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTerrorLevel_d, 0x28);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mIsReturnFromDemo_d, 0x2c);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mIsTimeOver_d, 0x30);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mIsNeedUnEquipWeapon_d, 0x34);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTargetPos_d, 0x38);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTargetVel_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTerrorEmitter_d, 0x40);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mVec44, 0x44);
        BOTW_CHECK_OFFSET(NPCTerrorAI, mTerrorState, 0x50);
    }
};
BOTW_CHECK_SIZE(NPCTerrorAI, 0x54);

} // namespace uking::ai
