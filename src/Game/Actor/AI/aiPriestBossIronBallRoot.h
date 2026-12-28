// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossIronBallRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossIronBallRoot* construct(PriestBossIronBallRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool handleMessage_(const ksys::Message& message);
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
    gptr<const be<s32>> mParam30{};
    sead::SafeString mActorName34{};
    be<u32> mSub3c{};
    u8 mPad40[0x8]{};
    be<u16> mField48{};
    u8 mPad4a[0x2]{};
    sead::Vector3f mTimer4c{};
    ActorLinkSlot mLink58{};
    u8 mPad7c[0xc]{};
    u8 mSourceLink88[0xc]{};
    sead::Vector3f mTargetOffset94{};
    u8 mPadA0[0xc]{};
    sead::Vector3f mTargetPosAc{};
    be<u32> mFieldB8{};
    be<s32> mLink58State{};
    u8 mPadC0[0x8]{};
    ActorLinkSlot mLinkC8{};
    u8 mPadEc[0x10]{};
    ActorLinkSlot mLinkFc{};
    be<s32> mLinkFcState{};
    u8 mPad124[0x20]{};
    u8 mSub144[0x10]{};
    be<u32> mField154{};
    sead::Vector3f mVec158{};
    be<u32> mLock164{};
    u8 mPad168[0x4]{};
    u8 mSub16c[0x34]{};
    be<u32> mSub1a0{};
    u8 mPad1a4[0xc]{};
    be<f32> mField1b0{};
    u8 mFlag1b4{};
    u8 mPad1b5[3]{};
    sead::Vector3f mVec1b8{};
    be<u32> mField1c4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mParam24, 0x24);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mParam30, 0x30);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mActorName34, 0x34);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub3c, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTimer4c, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLink58, 0x58);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSourceLink88, 0x88);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTargetOffset94, 0x94);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mTargetPosAc, 0xac);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFieldB8, 0xb8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLink58State, 0xbc);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkC8, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkFc, 0xfc);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLinkFcState, 0x120);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub144, 0x144);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField154, 0x154);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mVec158, 0x158);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mLock164, 0x164);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub16c, 0x16c);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mSub1a0, 0x1a0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mField1b0, 0x1b0);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mFlag1b4, 0x1b4);
        BOTW_CHECK_OFFSET(PriestBossIronBallRoot, mVec1b8, 0x1b8);
    }
};
BOTW_CHECK_SIZE(PriestBossIronBallRoot, 0x1c8);

} // namespace uking::ai
