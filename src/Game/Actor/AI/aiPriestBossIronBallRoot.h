// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossIronBallRoot : public ksys::act::ai::Ai {
  public:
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

    u8 mPad20[0x28]{};
    be<u16> mField48{};
    u8 mPad4a[0x0e]{};
    ActorLinkSlot mLink58{};
    u8 mPad7c[0x4c]{};
    ActorLinkSlot mLinkC8{};
    u8 mPadEc[0xc4]{};
    be<f32> mField1b0{};
    u8 mFlag1b4{};
    u8 mPad1b5[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLink58, 0x58);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkC8, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField1b0, 0x1b0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFlag1b4, 0x1b4);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBallRoot, 0x1b8);

} // namespace uking::ai
