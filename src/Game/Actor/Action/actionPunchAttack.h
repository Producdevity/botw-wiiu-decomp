// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PunchAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x08);
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<bool>> mIsGuardPierce_s{};
    gptr<const be<bool>> mIsForceGuardBreak_s{};
    gptr<const be<bool>> mIsIniviciblePierce_s{};
    gptr<const be<bool>> mIsImpulseLarge_s{};
    gptr<const be<bool>> mIsHeavy_s{};
    gptr<const be<bool>> mIsHammer_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mAtkBodyName_s[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PunchAttack, mAttackIntensity_s, 0x18);
        BOTW_CHECK_OFFSET(PunchAttack, mASName_s, 0x34);
        BOTW_CHECK_OFFSET(PunchAttack, mAtkBodyName_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(PunchAttack, 0x54);

} // namespace uking::action
