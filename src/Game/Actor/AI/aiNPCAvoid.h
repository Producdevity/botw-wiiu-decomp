// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCAvoid : public ksys::act::ai::Ai {
  public:
    static NPCAvoid* construct(NPCAvoid* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct CountdownTimer {
        be<f32> value{};
        be<f32> prevValue{};
        be<f32> step{};
    };
    BOTW_CHECK_SIZE(CountdownTimer, 0x0c);

    void handleFlee_();
    void handleAlert_();
    void handleCrouch_();
    void handleDive_();

    gptr<const be<s32>> mTargetTerrorLevel_s{};
    gptr<const be<s32>> mReleaseCrouchTime_s{};
    gptr<be<s32>> mTerrorLevel_d{};
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsReturnFromDemo_d{};
    gptr<be<bool>> mIsNeedUnEquipWeapon_d{};
    gptr<be<bool>> mIsSitting_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    gptr<ksys::act::BaseProcLink> mTerrorEmitter_d{};
    CountdownTimer mAlertWaitTimer{};
    CountdownTimer mDiveTimer{};
    CountdownTimer mCrouchTimer{};
    CountdownTimer mLevel5Timer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAvoid, mTargetTerrorLevel_s, 0x20);
        BOTW_CHECK_OFFSET(NPCAvoid, mReleaseCrouchTime_s, 0x24);
        BOTW_CHECK_OFFSET(NPCAvoid, mTerrorLevel_d, 0x28);
        BOTW_CHECK_OFFSET(NPCAvoid, mTerrorLayer_d, 0x2c);
        BOTW_CHECK_OFFSET(NPCAvoid, mIsReturnFromDemo_d, 0x30);
        BOTW_CHECK_OFFSET(NPCAvoid, mIsNeedUnEquipWeapon_d, 0x34);
        BOTW_CHECK_OFFSET(NPCAvoid, mIsSitting_d, 0x38);
        BOTW_CHECK_OFFSET(NPCAvoid, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCAvoid, mTargetVel_d, 0x40);
        BOTW_CHECK_OFFSET(NPCAvoid, mTerrorEmitter_d, 0x44);
        BOTW_CHECK_OFFSET(NPCAvoid, mAlertWaitTimer, 0x48);
        BOTW_CHECK_OFFSET(NPCAvoid, mDiveTimer, 0x54);
        BOTW_CHECK_OFFSET(NPCAvoid, mCrouchTimer, 0x60);
        BOTW_CHECK_OFFSET(NPCAvoid, mLevel5Timer, 0x6c);
    }
};
BOTW_CHECK_SIZE(NPCAvoid, 0x78);

} // namespace uking::ai
