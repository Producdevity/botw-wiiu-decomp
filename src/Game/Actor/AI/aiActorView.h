// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

struct ActorAwarenessView {
    BOTW_PAD(0x00, 0x1c4);
    gptr<const u8> mSubState{};
};
BOTW_CHECK_OFFSET(ActorAwarenessView, mSubState, 0x1c4);

struct ActorRootAiStatusView {
    BOTW_PAD(0x00, 0x16);
    be<u16> mField16{};
    BOTW_PAD(0x18, 0x94);
    be<s32> mStatus{};
};
BOTW_CHECK_OFFSET(ActorRootAiStatusView, mField16, 0x16);
BOTW_CHECK_OFFSET(ActorRootAiStatusView, mStatus, 0xac);

struct ActorFlags3B0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(ActorFlags3B0View, mFlags, 0x10);

struct ActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mFieldF4{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x4c);
    be<f32> mField274{};
    BOTW_PAD(0x278, 0xb8);
    gptr<void> mField330{};
    BOTW_PAD(0x334, 0x30);
    be<u32> mActorFlags2{};
    BOTW_PAD(0x368, 0x24);
    gptr<ActorAwarenessView> mAwareness{};
    gptr<ActorRootAiStatusView> mRootAi{};
    BOTW_PAD(0x394, 0xc);
    gptr<void> mPhysics{};
    BOTW_PAD(0x3a4, 0xc);
    gptr<ActorFlags3B0View> mFlags3B0{};
    BOTW_PAD(0x3b4, 0x83);
    u8 mInWaterFlag{};
    BOTW_PAD(0x438, 0x3c);
    be<f32> mWaterY{};
    BOTW_PAD(0x478, 0x84);
    be<u32> mField4fc{};
};
BOTW_CHECK_OFFSET(ActorView, mFieldF4, 0xf4);
BOTW_CHECK_OFFSET(ActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorView, mField274, 0x274);
BOTW_CHECK_OFFSET(ActorView, mField330, 0x330);
BOTW_CHECK_OFFSET(ActorView, mActorFlags2, 0x364);
BOTW_CHECK_OFFSET(ActorView, mAwareness, 0x38c);
BOTW_CHECK_OFFSET(ActorView, mRootAi, 0x390);
BOTW_CHECK_OFFSET(ActorView, mPhysics, 0x3a0);
BOTW_CHECK_OFFSET(ActorView, mFlags3B0, 0x3b0);
BOTW_CHECK_OFFSET(ActorView, mInWaterFlag, 0x437);
BOTW_CHECK_OFFSET(ActorView, mWaterY, 0x474);
BOTW_CHECK_OFFSET(ActorView, mField4fc, 0x4fc);

inline ActorView* actorView(ksys::act::Actor* actor) { return reinterpret_cast<ActorView*>(actor); }

struct GuardianActorView {
    BOTW_PAD(0x00, 0xe8c);
    be<u32> mFlagsE8C{};
};
BOTW_CHECK_OFFSET(GuardianActorView, mFlagsE8C, 0xe8c);

struct StalGiantActorView {
    BOTW_PAD(0x00, 0xa0c);
    be<u32> mFlagsA0C{};
    BOTW_PAD(0xa10, 0x4e0);
    u8 mSubObjEF0[0x4]{};
};
BOTW_CHECK_OFFSET(StalGiantActorView, mFlagsA0C, 0xa0c);
BOTW_CHECK_OFFSET(StalGiantActorView, mSubObjEF0, 0xef0);

} // namespace uking::ai
