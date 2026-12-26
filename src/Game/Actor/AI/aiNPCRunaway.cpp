// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRunaway.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include <cstring>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NpcGParamObjView {
    BOTW_PAD(0x00, 0xbc);
    be<u32> mFieldBC{};
};
BOTW_CHECK_OFFSET(NpcGParamObjView, mFieldBC, 0xbc);

struct NpcSub3B0View {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mFlags0C{};
};
BOTW_CHECK_OFFSET(NpcSub3B0View, mFlags0C, 0x0c);

struct NpcRunawayActorView {
    BOTW_PAD(0x00, 0x3b0);
    gptr<NpcSub3B0View> mSub3B0{};
};
BOTW_CHECK_OFFSET(NpcRunawayActorView, mSub3B0, 0x3b0);

struct NpcActorStateView {
    BOTW_PAD(0x00, 0xb6c);
    be<s32> mFieldB6C{};
    BOTW_PAD(0xb70, 0x0c);
    be<s32> mFieldB7C{};
};
BOTW_CHECK_OFFSET(NpcActorStateView, mFieldB6C, 0xb6c);
BOTW_CHECK_OFFSET(NpcActorStateView, mFieldB7C, 0xb7c);

} // namespace

NPCRunaway* NPCRunaway::construct(NPCRunaway* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCRunaway*>(detail::allocObject(0x168u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101317b4u);

    for (s32 off = 0x20; off < 0x48; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x48, 0x1eu);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x4d, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x101314e0u);
    for (s32 off = 0x50; off < 0x98; off += 4)
        detail::writeField<u32>(self, off, f_val);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x98));
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0xa4), 0x78u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0xa4), 10u, 12u, 0x027c4180u);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x11c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x158));
    detail::writeField<u32>(self, 0x164, f_val);
    return self;
}

bool NPCRunaway::init_(sead::Heap* heap) {
    (void)heap;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10131544u>;
    mNpcActor = dynamicCast<NpcType>(rawPtr(mActor), 0xe8u);
    auto* actor = reinterpret_cast<const ActorView*>(rawPtr(mActor));
    auto* gparam_obj = static_cast<const NpcGParamObjView*>(
        getGParamListObj(rawPtr(actor->mParamHandler->mGParamList), 38u));
    mGParamValue = gparam_obj->mFieldBC;
    return true;
}

void NPCRunaway::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0);

    auto* actorView = reinterpret_cast<NpcRunawayActorView*>(rawPtr(mActor));
    auto* sub = rawPtr(actorView->mSub3B0);
    sub->mFlags0C = static_cast<u32>(sub->mFlags0C) | 0x40000u;

    botw::abi::call<void>(0x02b42d9cu, rawPtr(mActor), mField11C);
    botw::abi::call<void>(0x027c08b0u, this, mField98);

    if (botw::abi::call<s32>(0x03394870u, rawPtr(mActor), 0x207cbce1u) != 0)
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));

    u8 retFromDemo = 0u;
    std::memcpy(&retFromDemo, rawPtr(mIsReturnFromDemo_d), 1);
    if (retFromDemo != 0u) {
        botw::abi::call<void>(0x027c09bcu, this);
        return;
    }

    if ((static_cast<u32>(static_cast<s32>(*mTerrorLayer_d)) & 0x100u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10131588u));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), key.ptr());
    }

    mFlag4D = 0u;
    if (auto* npc = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor))) {
        npc->mFieldB7C = 4;
        botw::abi::call<void>(0x02b41cd4u, rawPtr(mActor), 0x4u);
        auto* npc2 = reinterpret_cast<NpcActorStateView*>(rawPtr(mNpcActor));
        npc2->mFieldB6C = 0;
    }

    botw::abi::call<void>(0x027c0ab4u, this);
    botw::abi::call<void>(0x027c0b20u, this);
    botw::abi::call<void>(0x027c0e38u, this);
}

void NPCRunaway::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mCorneredDistance_s, "CorneredDistance");
    getStaticParam(&mStandRateTime_s, "StandRateTime");
    getStaticParam(&mStandingTime_s, "StandingTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

bool NPCRunaway::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ceacu, 0x1048cea8u, 0x10131504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101314f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101314e4u>>(type);
}

BOTW_EXPORT(0x027c0528, &NPCRunaway::construct);
BOTW_EXPORT(0x027c07f4, &NPCRunaway::init_);
BOTW_EXPORT(0x027c0e80, &NPCRunaway::enter_);
BOTW_EXPORT(0x027c37f8, &NPCRunaway::loadParams_);

BOTW_EXPORT(0x027c49b4, &NPCRunaway::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
