// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossIronBallRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossIronBallRoot* construct(PriestBossIronBallRoot* self, const InitArg* arg);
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

    u8 mPad20[0x4]{};
    gptr<const be<u32>> mParam24{};
    gptr<const be<u32>> mParam28{};
    gptr<const be<u32>> mParam2c{};
    u8 mPad30[0x4]{};
    sead::SafeString mActorName34{};
    be<u32> mSub3c{};
    u8 mPad40[0x8]{};
    be<u16> mField48{};
    u8 mPad4a[0x0e]{};
    ActorLinkSlot mLink58{};
    u8 mPad7c[0x4c]{};
    ActorLinkSlot mLinkC8{};
    u8 mPadEc[0xb4]{};
    be<u32> mSub1a0{};
    u8 mPad1a4[0xc]{};
    be<f32> mField1b0{};
    u8 mFlag1b4{};
    u8 mPad1b5[3]{};
    BOTW_PAD(0x1b8, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mParam24, 0x24);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mActorName34, 0x34);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub3c, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLink58, 0x58);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkC8, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub1a0, 0x1a0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField1b0, 0x1b0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFlag1b4, 0x1b4);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBallRoot, 0x1c8);

} // namespace uking::ai
