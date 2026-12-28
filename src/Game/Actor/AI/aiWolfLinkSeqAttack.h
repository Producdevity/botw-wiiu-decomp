// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkSeqAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDistBeginAttackAnimation_s{};
    gptr<const be<f32>> mAngleReqBeginAttackAnimationMin_s{};
    gptr<const be<f32>> mAngleReqBeginAttackAnimationMax_s{};
    gptr<const be<bool>> mPlayOnMissAI_s{};
    gptr<const be<bool>> mChargeChainAttackOnHit_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkSeqAttack, mDistBeginAttackAnimation_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkSeqAttack, mAngleReqBeginAttackAnimationMin_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkSeqAttack, mAngleReqBeginAttackAnimationMax_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkSeqAttack, mPlayOnMissAI_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkSeqAttack, mChargeChainAttackOnHit_s, 0x30);
    }
};
BOTW_CHECK_SIZE(WolfLinkSeqAttack, 0x34);

} // namespace uking::ai
