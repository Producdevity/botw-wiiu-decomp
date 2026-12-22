// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMove.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkRecord(void* base, u32 offset) {
    fieldAt<be<u32>>(base, offset) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 4u) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
}
#endif

} // namespace

NPCMove* NPCMove::construct(NPCMove* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCMove*>(kOperatorNew, 0x1f0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1012fd70u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    initSafeString(self, 0x24u);
    initSafeString(self, 0x2cu);
    for (u32 off = 0x34u; off <= 0x3bu; ++off)
        fieldAt<u8>(self, off) = 0u;

    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    initVec3(self, 0x40u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x4cu, 0.0f, 0.0f, -1.0f);

    for (u32 off = 0x58u; off <= 0x80u; off += 8u)
        initSafeString(self, off);
    for (u32 off = 0x88u; off <= 0xacu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x3cu;
    fieldAt<be<u32>>(self, 0xb4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xbcu) = 5u;
    for (u32 off = 0xc0u; off <= 0x168u; off += 8u)
        initSafeString(self, off);

    fieldAt<be<u32>>(self, 0x194u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x198u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x1a4u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x1a8u) = 0x08000009u;
    fieldAt<u8>(self, 0x1acu) = 0u;
    fieldAt<be<u32>>(self, 0x1b0u) = 0x1012f808u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1b4u);
    fieldAt<be<u32>>(self, 0x1c0u) = 0u;

    fieldAt<be<u32>>(self, 0x1e4u) = 0x1012f7d8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1c4u);
    initLinkRecord(self, 0x1d0u);
    fieldAt<u8>(self, 0x1e0u) = 0u;
    fieldAt<be<u32>>(self, 0x1e8u) = 0x01800003u;
    fieldAt<u8>(self, 0x1ecu) = 0u;
    fieldAt<be<u32>>(self, 0x1e4u) = 0x1012f820u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

struct MoveVecBuf {
    u8 data[16]{};
};
BOTW_CHECK_SIZE(MoveVecBuf, 16);

void NPCMove::loadParams_() {
    getStaticParam(&mTerritoryRange_s, "TerritoryRange");
    getStaticParam(&mDestination_s, "Destination");
    getStaticParam(&mMoveEndASName_s, "MoveEndASName");
}

bool NPCMove::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x08000078u) {
        mFlag36 = 1u;
        if (const auto* speed = static_cast<const be<f32>*>(msgData(msg)))
            mFloat3C = static_cast<f32>(*speed);
        botw::GuestLocal<MoveVecBuf> buf;
        botw::abi::call<void>(0x027a9ce8u, buf.ptr(), this);
        botw::abi::call<void>(0x027a9b3cu, this, buf.ptr());
    }
    if (fieldAt<u8>(this, 0x1e0u) == 0u)
        return botw::abi::call<bool>(0x02b343fcu, reinterpret_cast<u8*>(this) + 0x1c4u, &msg);
    return false;
}

BOTW_EXPORT(0x027a6a3c, &NPCMove::construct);
BOTW_EXPORT(0x027a71e8, &NPCMove::init_);
BOTW_EXPORT(0x027afd18, &NPCMove::leave_);
BOTW_EXPORT(0x027b0910, &NPCMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b00a4, &NPCMove::loadParams_);
BOTW_EXPORT(0x027b0138, &NPCMove::handleMessage_);

} // namespace uking::ai
