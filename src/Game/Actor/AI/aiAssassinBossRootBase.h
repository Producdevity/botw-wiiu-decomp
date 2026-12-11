// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossRootBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ActorLinkSlot {
        u8 mData[0x1c]{};
        u8 mFlag{};
        u8 mPad[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(ActorLinkSlot, 0x24);

    u8 mStatePad[0x110]{};
    gptr<const be<s32>> mRockBallDamage_s{};
    gptr<const be<f32>> mChangeModeLifeRatio_s{};
    ActorLinkSlot mActorLinkA{};
    ActorLinkSlot mActorLinkB{};
    be<f32> mTimer{};
    u8 mField184[0x18]{};
    be<u32> mField19c{};
    be<u32> mField1a0{};
    be<u32> mField1a4{};
    be<u32> mField1a8{};
    be<u32> mField1ac{};
    be<s32> mRockBallDamageCached{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mRockBallDamage_s, 0x130);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mChangeModeLifeRatio_s, 0x134);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mActorLinkA, 0x138);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mActorLinkB, 0x15c);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mTimer, 0x180);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mField19c, 0x19c);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mField1a4, 0x1a4);
        BOTW_CHECK_OFFSET(AssassinBossRootBase, mRockBallDamageCached, 0x1b0);
    }
};
BOTW_CHECK_SIZE(AssassinBossRootBase, 0x1b4);

} // namespace uking::ai
