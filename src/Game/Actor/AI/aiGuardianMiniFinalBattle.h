// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniFinalBattle : public ksys::act::ai::Ai {
  public:
    static GuardianMiniFinalBattle* construct(GuardianMiniFinalBattle* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mASSlotRight_s{};
    gptr<const be<s32>> mASSlotLeft_s{};
    gptr<const be<s32>> mASSlotBack_s{};
    gptr<const be<s32>> mAttackHitNum_s{};
    gptr<const be<bool>> mIsPreAttackMove_s{};
    gptr<const be<f32>> mRotNeckRate_s{};
    gptr<be<s32>> mGuardianMiniChanceTimeState_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mASSlotRight_s, 0x4c);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mASSlotLeft_s, 0x50);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mASSlotBack_s, 0x54);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mAttackHitNum_s, 0x58);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mIsPreAttackMove_s, 0x5c);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mRotNeckRate_s, 0x60);
        BOTW_CHECK_OFFSET(GuardianMiniFinalBattle, mGuardianMiniChanceTimeState_a, 0x64);
    }
};
BOTW_CHECK_SIZE(GuardianMiniFinalBattle, 0x68);

} // namespace uking::ai
