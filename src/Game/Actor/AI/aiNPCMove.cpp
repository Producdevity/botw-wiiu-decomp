// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012f7f8u>;

struct NamedActorView {
    u8 pad0[4];
    sead::SafeString name;
    BOTW_PAD(0x0c, 0x384);
    gptr<void> mSub390{};
    BOTW_PAD(0x394, 0x70);
    gptr<void> mSub404{};
};
BOTW_CHECK_OFFSET(NamedActorView, name, 0x4);
BOTW_CHECK_OFFSET(NamedActorView, mSub390, 0x390);
BOTW_CHECK_OFFSET(NamedActorView, mSub404, 0x404);

struct NpcSub390View {
    BOTW_PAD(0x00, 0xd0);
    be<u16> mFlagsD0{};
};
BOTW_CHECK_OFFSET(NpcSub390View, mFlagsD0, 0xd0);

struct NpcSub404View {
    BOTW_PAD(0x00, 0x50);
    sead::SafeString mName50{};
};
BOTW_CHECK_OFFSET(NpcSub404View, mName50, 0x50);

struct NpcObjView {
    BOTW_PAD(0x00, 0xb34);
    be<u32> mFlagsB34{};
    BOTW_PAD(0xb38, 0x48);
    be<u32> mValB80{};
};
BOTW_CHECK_OFFSET(NpcObjView, mFlagsB34, 0xb34);
BOTW_CHECK_OFFSET(NpcObjView, mValB80, 0xb80);

bool safeStrEq(sead::SafeString* a, sead::SafeString* b) {
    virtualCall<void>(a, 0x4u, 2);
    virtualCall<void>(a, 0x4u, 2);
    const char* pa = a->cstr();
    virtualCall<void>(b, 0x4u, 2);
    const char* pb = b->cstr();
    if (pa == pb)
        return true;
    const char* p1 = a->cstr();
    const char* p2 = b->cstr();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(p1[i]);
        const u8 c2 = static_cast<u8>(p2[i]);
        if (c1 != c2)
            return false;
        if (c1 == 0u)
            return true;
    }
    return false;
}

} // namespace

void NPCMove::leave_() {
    auto* av = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    auto* sub404 = reinterpret_cast<NpcSub404View*>(rawPtr(av->mSub404));

    if (npc != nullptr && sub404 != nullptr) {
        bool early = false;
        if (botw::abi::call<u32>(0x030ea31cu, rawPtr(av->mSub390)) != 0u) {
            early = true;
        } else {
            auto* av2 = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
            auto* sub390 = reinterpret_cast<NpcSub390View*>(rawPtr(av2->mSub390));
            if ((static_cast<u16>(sub390->mFlagsD0) & 0x20u) != 0u)
                early = true;
        }

        if (early) {
            reinterpret_cast<NpcObjView*>(rawPtr(mNpc))->mValB80 = 0u;
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            mFloat3C = 0.0f;
            mFlag36 = 0u;
            if (!(static_cast<f32>(mFloat4C) > 1.1920928955078125e-07f))
                botw::abi::call<void>(0x0379c1b4u, rawPtr(mActor), 52u, 0u);
            return;
        }

        botw::GuestLocal<sead::SafeString> cur_name(
            botw::abi::call<const char*>(0x030ea5e4u, this));
        if (!safeStrEq(&sub404->mName50, cur_name.ptr())) {
            reinterpret_cast<NpcObjView*>(rawPtr(mNpc))->mValB80 = 0u;
            bool need_flag = false;
            botw::GuestLocal<sead::SafeString> s_arrive(rodataStr<0x1012fd20u>("到着"));
            if (botw::abi::call<u32>(0x037b82e8u, this, s_arrive.ptr()) != 0u) {
                botw::GuestLocal<sead::SafeString> s_sleep(rodataStr<0x1012f6d8u>("Sleep"));
                botw::GuestLocal<sead::SafeString> n1(
                    botw::abi::call<const char*>(0x030ea5e4u, this));
                bool is_sleep = safeStrEq(n1.ptr(), s_sleep.ptr());
                if (!is_sleep) {
                    botw::GuestLocal<sead::SafeString> s_sleep2(rodataStr<0x1012f6f0u>("Sleep2"));
                    botw::GuestLocal<sead::SafeString> n2(
                        botw::abi::call<const char*>(0x030ea5e4u, this));
                    is_sleep = safeStrEq(n2.ptr(), s_sleep2.ptr());
                }
                if (is_sleep)
                    need_flag = true;
            } else {
                botw::GuestLocal<sead::SafeString> s_wake(rodataStr<0x1012fd28u>("身体を起こす"));
                if (botw::abi::call<u32>(0x037b82e8u, this, s_wake.ptr()) != 0u) {
                    botw::GuestLocal<sead::SafeString> s_sleep(rodataStr<0x1012f6d8u>("Sleep"));
                    botw::GuestLocal<sead::SafeString> n1(
                        botw::abi::call<const char*>(0x030ea5e4u, this));
                    bool is_sleep = safeStrEq(n1.ptr(), s_sleep.ptr());
                    if (!is_sleep) {
                        botw::GuestLocal<sead::SafeString> s_sleep2(
                            rodataStr<0x1012f6f0u>("Sleep2"));
                        botw::GuestLocal<sead::SafeString> n2(
                            botw::abi::call<const char*>(0x030ea5e4u, this));
                        is_sleep = safeStrEq(n2.ptr(), s_sleep2.ptr());
                    }
                    if (is_sleep)
                        need_flag = true;
                }
            }
            if (need_flag) {
                auto* npc2 = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
                npc2->mFlagsB34 = static_cast<u32>(npc2->mFlagsB34) | 0x80000u;
            }
        }
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x027a8160u, this, 0u);
        botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
        mFlag36 = 0u;
        mFloat3C = 0.0f;
    }

    if (!(static_cast<f32>(mFloat4C) > 1.1920928955078125e-07f))
        botw::abi::call<void>(0x0379c1b4u, rawPtr(mActor), 52u, 0u);
}

bool NPCMove::init_(sead::Heap* heap) {
    (void)heap;
    mNpc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u);

    auto* actor = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> special(rodataStr<0x1012f844u>("Npc_Special"));
    virtualCall<void>(&actor->name, 0x4u, 2);
    virtualCall<void>(&actor->name, 0x4u, 2);
    const char* a = actor->name.cstr();
    virtualCall<void>(special.ptr(), 0x4u, 2);
    const char* b = special->cstr();

    bool equal = (a == b);
    if (!equal) {
        const char* p1 = actor->name.cstr();
        const char* p2 = special->cstr();
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(p1[i]);
            const u8 c2 = static_cast<u8>(p2[i]);
            if (c1 != c2)
                break;
            if (c1 == 0u) {
                equal = true;
                break;
            }
        }
    }
    if (equal)
        mIsSpecialNpc = 1u;
    return true;
}

bool NPCMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce74u, 0x1048ce70u, 0x1012f780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f6f8u>>(type);
}

void NPCMove::loadParams_() {
    getStaticParam(&mTerritoryRange_s, "TerritoryRange");
    getStaticParam(&mDestination_s, "Destination");
    getStaticParam(&mMoveEndASName_s, "MoveEndASName");
}

BOTW_EXPORT(0x027a71e8, &NPCMove::init_);
BOTW_EXPORT(0x027afd18, &NPCMove::leave_);
BOTW_EXPORT(0x027b0910, &NPCMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b00a4, &NPCMove::loadParams_);

} // namespace uking::ai
