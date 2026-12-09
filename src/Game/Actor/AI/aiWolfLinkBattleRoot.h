// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkBattleRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAttackIntiationRange_s{};
    gptr<const be<f32>> mChanceToBarkOnAttackFail_s{};
    gptr<const be<bool>> mUseChainAttack_s{};
    gptr<be<f32>> mKeepTargetRange_d{};
    be<f32> mAttackIntiationRangeSq{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkBattleRoot, mAttackIntiationRange_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkBattleRoot, mChanceToBarkOnAttackFail_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkBattleRoot, mUseChainAttack_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkBattleRoot, mKeepTargetRange_d, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkBattleRoot, mAttackIntiationRangeSq, 0x30);
    }
};
BOTW_CHECK_SIZE(WolfLinkBattleRoot, 0x34);

} // namespace uking::ai
