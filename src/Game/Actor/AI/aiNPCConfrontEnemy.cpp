// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCConfrontEnemy.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct ActorSub3b0View {
    BOTW_PAD(0x0, 0x0c);
    be<u32> mFlagsC;
};
BOTW_CHECK_OFFSET(ActorSub3b0View, mFlagsC, 0x0c);

struct ConfrontActorView {
    BOTW_PAD(0x0, 0x394);
    gptr<void> mSub394;
    BOTW_PAD(0x398, 0x18);
    gptr<ActorSub3b0View> mSub3b0;
};
BOTW_CHECK_OFFSET(ConfrontActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ConfrontActorView, mSub3b0, 0x3b0);

struct NpcExtView {
    BOTW_PAD(0x0, 0xb6c);
    be<u32> mFieldB6c;
    BOTW_PAD(0xb70, 0x0c);
    be<u32> mFieldB7c;
};
BOTW_CHECK_OFFSET(NpcExtView, mFieldB6c, 0xb6c);
BOTW_CHECK_OFFSET(NpcExtView, mFieldB7c, 0xb7c);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

NPCConfrontEnemy* NPCConfrontEnemy::construct(NPCConfrontEnemy* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCConfrontEnemy*>(detail::allocObject(0x160u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1012e948u);

    for (s32 off = 0x20; off < 0x4c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x4c; off <= 0x50; ++off)
        detail::writeField<u8>(self, off, 0u);

    const u32 f_600 = detail::readGlobal<u32>(0x1012e600u);
    for (s32 off = 0x54; off <= 0x84; off += 12) {
        detail::writeField<u32>(self, off, f_600);
        detail::writeField<u32>(self, off + 4, f_600);
        detail::writeField<u32>(self, off + 8, f_600);
    }

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x90));
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x9c), 0x78u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x9c), 10u, 0x0cu, 0x0279ef30u);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x114));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x150));
    detail::writeField<u32>(self, 0x15c, f_600);
    return self;
}

void NPCConfrontEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (rawPtr(mNpcActor48) == nullptr) {
        aiSetFailed(this);
        return;
    }

    auto* actor = reinterpret_cast<ConfrontActorView*>(rawPtr(mActor));
    auto* sub3b0 = rawPtr(actor->mSub3b0);
    sub3b0->mFlagsC = static_cast<u32>(sub3b0->mFlagsC) | 0x00040000u;

    actor = reinterpret_cast<ConfrontActorView*>(rawPtr(mActor));
    {
        botw::GuestLocal<sead::SafeString> empty(rodataStr<0x1012e6f4u>(""));
        botw::abi::call<void>(0x0370ee34u, rawPtr(actor->mSub394), 59u, empty.ptr(), 0u);
    }
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
    botw::abi::call<void>(0x02b42d9cu, rawPtr(mActor), mSub114);
    botw::abi::call<void>(0x0279a71cu, this, mSub90);

    if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0x207cbce1u) != 0u)
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));

    if (*reinterpret_cast<const u8*>(rawPtr(mIsReturnFromDemo_d)) != 0u) {
        botw::abi::call<void>(0x0279aa38u, this, 1u);
        return;
    }

    if ((static_cast<u32>(static_cast<s32>(*rawPtr(mTerrorLayer_d))) & 0x100u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e70cu>("TerrorAnimal"));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), key.ptr());
    }

    mFlag50 = 0u;
    mFlag4c = 0u;
    mFlag4d = 0u;
    mFlag4f = 0u;
    mFlag4e = 0u;
    reinterpret_cast<NpcExtView*>(rawPtr(mNpcActor48))->mFieldB7c = 4u;
    botw::abi::call<void>(0x02b41cd4u, rawPtr(mActor), 0x4u);
    reinterpret_cast<NpcExtView*>(rawPtr(mNpcActor48))->mFieldB6c = 0u;
    botw::abi::call<void>(0x0279ac0cu, this);
    botw::abi::call<void>(0x0279ac74u, this);

    if (botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0279ef78u);
        pack->mCount = 0;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e700u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x1012e6f8u>("抜刀"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0279f014u, 0u, 0u);
    } else if (botw::abi::call<u32>(0x0279af78u, this, 0u) != 0u) {
        botw::abi::call<void>(0x0279b250u, this);
    } else {
        botw::abi::call<void>(0x0279aa38u, this, 1u);
    }
}

bool NPCConfrontEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce3cu, 0x1048ce38u, 0x1012e624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012e614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012e604u>>(type);
}

void NPCConfrontEnemy::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mRewardDistance_s, "RewardDistance");
    getStaticParam(&mTerrorDistAfterPlayerRescue_s, "TerrorDistAfterPlayerRescue");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

BOTW_EXPORT(0x0279a3dc, &NPCConfrontEnemy::construct);
BOTW_EXPORT(0x0279b3a0, &NPCConfrontEnemy::enter_);
BOTW_EXPORT(0x0279fb48, &NPCConfrontEnemy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0279e4e0, &NPCConfrontEnemy::loadParams_);

} // namespace uking::ai
