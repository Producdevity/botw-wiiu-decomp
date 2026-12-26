// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

class LynelRoot : public ksys::act::ai::Ai {
  public:
    static LynelRoot* construct(LynelRoot* self, const InitArg* arg);
    static void destroy(LynelRoot* self, u32 flags);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x20]{};
    gptr<const be<bool>> mIsNearCreate_m{};
    u8 mPad44[0xec]{};
    gptr<const be<u32>> mField130{};
    gptr<const be<f32>> mParam134{};
    sead::SafeString mExtraActor138{};
    sead::SafeString mExtraSlot140{};
    sead::SafeString mActorName148{};
    sead::SafeString mSlotNames150[3]{};
    be<u32> mParam168{};
    BOTW_PAD(0x16c, 0x4);
    gptr<be<u32>> mFlagPtr170{};
    BOTW_PAD(0x174, 0x4);
    gptr<gptr<void>> mOutPtr178{};
    gptr<gptr<void>> mOutPtr17c{};
    be<u32> mSub180{};
    BOTW_PAD(0x184, 0x24);
    be<u32> mSub1a8{};
    BOTW_PAD(0x1ac, 0x8);
    be<f32> mFloat1b4{};
    BOTW_PAD(0x1b8, 0x124);
    be<u32> mSub2dc{};
    BOTW_PAD(0x2e0, 0x4);
    be<u32> mFlag2e4{};
    u8 mPad2e8[0x8]{};
    actor::BoneKey mFrontLegKey{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelRoot, mIsNearCreate_m, 0x40);
        BOTW_CHECK_OFFSET(LynelRoot, mField130, 0x130);
        BOTW_CHECK_OFFSET(LynelRoot, mParam134, 0x134);
        BOTW_CHECK_OFFSET(LynelRoot, mExtraActor138, 0x138);
        BOTW_CHECK_OFFSET(LynelRoot, mExtraSlot140, 0x140);
        BOTW_CHECK_OFFSET(LynelRoot, mActorName148, 0x148);
        BOTW_CHECK_OFFSET(LynelRoot, mSlotNames150, 0x150);
        BOTW_CHECK_OFFSET(LynelRoot, mParam168, 0x168);
        BOTW_CHECK_OFFSET(LynelRoot, mFlagPtr170, 0x170);
        BOTW_CHECK_OFFSET(LynelRoot, mOutPtr178, 0x178);
        BOTW_CHECK_OFFSET(LynelRoot, mOutPtr17c, 0x17c);
        BOTW_CHECK_OFFSET(LynelRoot, mSub180, 0x180);
        BOTW_CHECK_OFFSET(LynelRoot, mSub1a8, 0x1a8);
        BOTW_CHECK_OFFSET(LynelRoot, mFloat1b4, 0x1b4);
        BOTW_CHECK_OFFSET(LynelRoot, mSub2dc, 0x2dc);
        BOTW_CHECK_OFFSET(LynelRoot, mFlag2e4, 0x2e4);
        BOTW_CHECK_OFFSET(LynelRoot, mFrontLegKey, 0x2f0);
    }
};
BOTW_CHECK_SIZE(LynelRoot, 0x2f4);

} // namespace uking::ai
