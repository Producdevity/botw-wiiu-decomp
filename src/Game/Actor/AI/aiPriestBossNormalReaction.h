// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossNormalReaction : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<bool>> mIsUseQuickRecover_s{};
    gptr<be<bool>> mPriestBossUrbosasFuryEShock_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    u8 mField48[0x25]{};
    u8 mField6d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossNormalReaction, mIsUseQuickRecover_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossNormalReaction, mPriestBossUrbosasFuryEShock_a, 0x40);
        BOTW_CHECK_OFFSET(PriestBossNormalReaction, mPriestBossMetaAIUnit_a, 0x44);
        BOTW_CHECK_OFFSET(PriestBossNormalReaction, mField48, 0x48);
        BOTW_CHECK_OFFSET(PriestBossNormalReaction, mField6d, 0x6d);
    }
};
BOTW_CHECK_SIZE(PriestBossNormalReaction, 0x70);

} // namespace uking::ai
