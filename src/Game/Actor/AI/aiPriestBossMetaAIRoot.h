// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossMetaAIRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossMetaAIRoot* construct(PriestBossMetaAIRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<be<s32>> mLife_a{};
    gptr<be<s32>> mMaxLife_a{};
    gptr<gptr<void>> mBossMgr_a{};
    gptr<const be<s32>> mLife_s{};
    gptr<const be<f32>> mPlayerRecoverFromFallFrames_s{};
    sead::SafeString mBowActorName_s{};
    sead::SafeString mArrowActorName_s{};
    sead::SafeString mWeaponActorName_s{};
    sead::SafeString mThunderActorName_s{};
    gptr<const be<s32>> mPriestBossStartPhase_m{};
    sead::SafeString mUniqueNameMessageLabel_m{};
    BOTW_PAD(0x60, 0x64);
    gptr<void> mBossMgr{};
    be<s32> mPhase{};
    be<s32> mFieldCC{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mLife_a, 0x20);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mMaxLife_a, 0x24);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mBossMgr_a, 0x28);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mLife_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mPlayerRecoverFromFallFrames_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mBowActorName_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mArrowActorName_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mWeaponActorName_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mThunderActorName_s, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mPriestBossStartPhase_m, 0x54);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mUniqueNameMessageLabel_m, 0x58);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mBossMgr, 0xc4);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mPhase, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossMetaAIRoot, mFieldCC, 0xcc);
    }
};
BOTW_CHECK_SIZE(PriestBossMetaAIRoot, 0xd0);

} // namespace uking::ai
