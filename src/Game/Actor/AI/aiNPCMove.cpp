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
    BOTW_PAD(0x0c, 0x48);
    u8 mFlag54{};
    BOTW_PAD(0x55, 0x19b);
    be<u32> mVal1F0{};
    be<u32> mVal1F4{};
    BOTW_PAD(0x1f8, 0x198);
    gptr<void> mSub390{};
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x6c);
    gptr<void> mSub404{};
};
BOTW_CHECK_OFFSET(NamedActorView, name, 0x4);
BOTW_CHECK_OFFSET(NamedActorView, mFlag54, 0x54);
BOTW_CHECK_OFFSET(NamedActorView, mVal1F0, 0x1f0);
BOTW_CHECK_OFFSET(NamedActorView, mVal1F4, 0x1f4);
BOTW_CHECK_OFFSET(NamedActorView, mSub390, 0x390);
BOTW_CHECK_OFFSET(NamedActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(NamedActorView, mSub404, 0x404);

struct NpcSub390View {
    BOTW_PAD(0x00, 0xd0);
    be<u16> mFlagsD0{};
};
BOTW_CHECK_OFFSET(NpcSub390View, mFlagsD0, 0xd0);

struct NpcSub404View {
    BOTW_PAD(0x00, 0x50);
    sead::SafeString mName50{};
    BOTW_PAD(0x58, 0x08);
    sead::SafeString mName60{};
    BOTW_PAD(0x68, 0x08);
    sead::SafeString mName70{};
    BOTW_PAD(0x78, 0x3b);
    u8 mFlagB3{};
    BOTW_PAD(0xb4, 0x0c);
    sead::SafeString mStrsC0[6]{};
    be<u32> mWordsF0[14]{};
    sead::SafeString mStrs128[17]{};
};
BOTW_CHECK_OFFSET(NpcSub404View, mName50, 0x50);
BOTW_CHECK_OFFSET(NpcSub404View, mName60, 0x60);
BOTW_CHECK_OFFSET(NpcSub404View, mName70, 0x70);
BOTW_CHECK_OFFSET(NpcSub404View, mFlagB3, 0xb3);
BOTW_CHECK_OFFSET(NpcSub404View, mStrsC0, 0xc0);
BOTW_CHECK_OFFSET(NpcSub404View, mWordsF0, 0xf0);
BOTW_CHECK_OFFSET(NpcSub404View, mStrs128, 0x128);

struct NpcObjView {
    BOTW_PAD(0x00, 0xb34);
    be<u32> mFlagsB34{};
    BOTW_PAD(0xb38, 0x2c);
    sead::SafeString mNameB64{};
    BOTW_PAD(0xb6c, 0x14);
    be<u32> mValB80{};
};
BOTW_CHECK_OFFSET(NpcObjView, mFlagsB34, 0xb34);
BOTW_CHECK_OFFSET(NpcObjView, mNameB64, 0xb64);
BOTW_CHECK_OFFSET(NpcObjView, mValB80, 0xb80);

sead::SafeString* safeStrAt(void* base, u32 offset) {
    return reinterpret_cast<sead::SafeString*>(reinterpret_cast<u8*>(base) + offset);
}

void assignSafeString(sead::SafeString* dst, const char* src) {
    botw::GuestLocal<sead::SafeString> tmp(src);
    botw::abi::call<void>(0x030b0cb8u, dst, tmp.ptr());
}

template <u32 FallbackGlobalAddr>
void assignSafeStringOrGlobal(sead::SafeString* dst, const char* src) {
    if (*src == '\0')
        src = rawPtr(botw::global_at<gptr<const char>, FallbackGlobalAddr>());
    assignSafeString(dst, src);
}

void copyToFixedString(sead::FixedSafeString<0x20>* dst, const sead::SafeString* src) {
    src->callAssureTermination();
    char* const d = const_cast<char*>(dst->cstr());
    const char* const s = src->cstr();
    if (d == s)
        return;
    s32 len = src->calcLength();
    const s32 cap = static_cast<s32>(dst->mBufferSize);
    if (len >= cap)
        len = cap - 1;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04004fd0u, d, s, len, 0u);
#else
    if (len > 0)
        std::memmove(d, s, static_cast<std::size_t>(len));
#endif
    d[len] = '\0';
}

void appendToFixedString(sead::FixedSafeString<0x20>* dst, const sead::SafeString* src) {
    const s32 orig_len = dst->calcLength();
    const s32 cur = orig_len < 0 ? 0 : orig_len;
    s32 add_len = src->calcLength();
    const s32 avail = static_cast<s32>(dst->mBufferSize) - cur;
    if (add_len >= avail)
        add_len = avail - 1;
    if (add_len > 0) {
        src->callAssureTermination();
        char* const d = const_cast<char*>(dst->cstr());
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x04004fd0u, d + cur, src->cstr(), add_len, 0u);
#else
        std::memmove(d + cur, src->cstr(), static_cast<std::size_t>(add_len));
#endif
        if (orig_len < cur + add_len)
            d[cur + add_len] = '\0';
    }
}

void setNpcSleepTimerDefaults(void* self) {
    const u32 c_f840 = static_cast<u32>(botw::global_at<be<u32>, 0x1012f840u>());
    const u32 c_fb10 = static_cast<u32>(botw::global_at<be<u32>, 0x1012fb10u>());
    const u32 c_f6c0 = static_cast<u32>(botw::global_at<be<u32>, 0x1012f6c0u>());
    fieldAt<u8>(self, 0x39u) = 0u;
    fieldAt<be<u32>>(self, 0x40u) = c_f840;
    fieldAt<be<u32>>(self, 0x44u) = c_f840;
    fieldAt<be<u32>>(self, 0x48u) = c_f6c0;
    fieldAt<be<u32>>(self, 0x4cu) = c_fb10;
    fieldAt<be<u32>>(self, 0x50u) = c_fb10;
    fieldAt<be<u32>>(self, 0x54u) = c_f840;
}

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

void NPCMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    auto* actor = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    NpcSub404View* sub404 =
        npc != nullptr ? reinterpret_cast<NpcSub404View*>(rawPtr(actor->mSub404)) : nullptr;
    if (npc == nullptr || sub404 == nullptr || botw::abi::call<u32>(0x037966a8u, actor) == 0u ||
        virtualCall<u32>(rawPtr(mActor), 0xe8u, 44u) == 0u) {
        setFailed();
        return;
    }

    for (u32 i = 0; i < 6u; ++i)
        botw::abi::call<void>(0x030b0cb8u, safeStrAt(this, 0x58u + i * 8u), &sub404->mStrsC0[i]);
    for (u32 i = 0; i < 14u; ++i)
        fieldAt<be<u32>>(this, 0x88u + i * 4u) = sub404->mWordsF0[i];
    for (u32 i = 0; i < 17u; ++i)
        botw::abi::call<void>(0x030b0cb8u, safeStrAt(this, 0xc0u + i * 8u), &sub404->mStrs128[i]);

    npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    if (!safeStrEq(&npc->mNameB64, &sub404->mName50) &&
        !safeStrEq(&npc->mNameB64, &sub404->mName70)) {
        botw::GuestLocal<sead::SafeString> empty_a(rodataStr<0x1012fb30u>(""));
        botw::abi::call<void>(0x030b0cb8u, &reinterpret_cast<NpcObjView*>(rawPtr(mNpc))->mNameB64,
                              empty_a.ptr());
        botw::GuestLocal<sead::SafeString> empty_b(rodataStr<0x1012fb30u>(""));
        botw::abi::call<void>(0x030b0cb8u, &sub404->mName60, empty_b.ptr());
    }
    setNpcSleepTimerDefaults(this);

    auto isCurrentName = [this](const char* target) {
        botw::GuestLocal<sead::SafeString> cur(getName());
        botw::GuestLocal<sead::SafeString> key(target);
        return safeStrEq(cur.ptr(), key.ptr());
    };
    auto isSleepState = [&isCurrentName]() {
        return isCurrentName(rodataStr<0x1012f6d8u>("Sleep")) ||
               isCurrentName(rodataStr<0x1012f6f0u>("Sleep2"));
    };

    if (isSleepState()) {
        void* sub394 = rawPtr(reinterpret_cast<NamedActorView*>(rawPtr(mActor))->mSub394);
        botw::GuestLocal<sead::SafeString> key_fb34(rodataStr<0x1012fb34u>(""));
        const bool match = safeStrEq(safeStrAt(this, 0x140u), key_fb34.ptr());
        botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x1fu, match ? 1u : 0u, 1u);
    }

    u8* npc_bytes = reinterpret_cast<u8*>(rawPtr(mNpc));
    bool has_sub540 = false;
#if BOTW_GUEST_LAYOUT
    has_sub540 = (botw::host_to_guest(npc_bytes) + 0x540u) != 0u;
#else
    has_sub540 = (npc_bytes + 0x540u) != nullptr;
#endif
    if (has_sub540)
        virtualCall<void>(npc_bytes + 0x540u, 0x44u, 1u);

    assignSafeStringOrGlobal<0x104632a8u>(safeStrAt(this, 0x148u), safeStrAt(this, 0x58u)->cstr());
    assignSafeStringOrGlobal<0x104632a8u>(safeStrAt(this, 0x150u), safeStrAt(this, 0x60u)->cstr());
    if (*sub404->mName60.cstr() != '\0') {
        assignSafeString(safeStrAt(this, 0x148u),
                         rawPtr(botw::global_at<gptr<const char>, 0x104632a8u>()));
        assignSafeString(safeStrAt(this, 0x150u),
                         rawPtr(botw::global_at<gptr<const char>, 0x104632a8u>()));
    }

    if (isCurrentName(rodataStr<0x1012fb14u>(""))) {
        assignSafeStringOrGlobal<0x104632acu>(safeStrAt(this, 0x158u),
                                              safeStrAt(this, 0x80u)->cstr());
        if (*safeStrAt(this, 0x70u)->cstr() == '\0') {
            assignSafeString(safeStrAt(this, 0x160u),
                             rawPtr(botw::global_at<gptr<const char>, 0x104632acu>()));
        } else {
            assignSafeString(safeStrAt(this, 0x160u), safeStrAt(this, 0x80u)->cstr());
        }
    } else {
        assignSafeStringOrGlobal<0x104632acu>(safeStrAt(this, 0x158u),
                                              safeStrAt(this, 0x68u)->cstr());
        assignSafeStringOrGlobal<0x104632acu>(safeStrAt(this, 0x160u),
                                              safeStrAt(this, 0x70u)->cstr());
    }
    assignSafeStringOrGlobal<0x104632acu>(safeStrAt(this, 0x168u), safeStrAt(this, 0x78u)->cstr());

    fieldAt<u8>(this, 0x34u) = 0u;
    botw::GuestLocal<sead::FixedSafeString<0x20>> fixed_str(sead::SafeString::NoInitTag{});
    fixed_str->mStringTop = fixed_str->mBuffer;
    fixed_str->mBufferSize = 0x20;
#if BOTW_GUEST_LAYOUT
    fixed_str->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    fixed_str->assureTerminationImpl_();
#if BOTW_GUEST_LAYOUT
    fixed_str->mVtable = gptr<const void>::from_raw(0x1012f708u);
#endif
    botw::GuestLocal<sead::SafeString> prefix(rodataStr<0x1012fb3cu>(""));
    copyToFixedString(fixed_str.ptr(), prefix.ptr());

#if BOTW_GUEST_LAYOUT
    fixed_str->mVtable = gptr<const void>::from_raw(0x1012f738u);
#endif
    botw::GuestLocal<sead::SafeString> key_fb14(rodataStr<0x1012fb14u>(""));
    if (safeStrEq(&sub404->mName50, key_fb14.ptr())) {
        appendToFixedString(fixed_str.ptr(), &sub404->mName70);
    } else {
        copyToFixedString(fixed_str.ptr(), &mDestination_s);
    }
    botw::GuestLocal<sead::SafeString> suffix(rodataStr<0x1012fb20u>(""));
    appendToFixedString(fixed_str.ptr(), suffix.ptr());

    botw::GuestLocal<sead::SafeString> key_fb30(rodataStr<0x1012fb30u>(""));
    if (botw::abi::call<u32>(0x0339a630u, rawPtr(mActor), fixed_str.ptr(), key_fb30.ptr(), 0u) !=
        0u) {
        fieldAt<u8>(this, 0x34u) = 1u;
    }

    const u32 global_flag = botw::abi::call<u32>(0x02b40030u, 1u);
    const u32 use_flag = (global_flag != 0u && fieldAt<u8>(this, 0x34u) != 0u) ? 1u : 0u;
    if (botw::abi::call<u32>(0x027a7338u, this, reinterpret_cast<u8*>(this) + 0x17cu,
                             reinterpret_cast<u8*>(this) + 0x188u, use_flag) == 0u) {
        botw::abi::call<void>(0x037b8284u, this, rodataStr<0x1012fb4cu>(""), 0u);
        return;
    }

    actor = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    bool flag_23 = false;
    if (actor->mFlag54 != 1u &&
        (static_cast<u32>(actor->mVal1F4) != 0u || static_cast<u32>(actor->mVal1F0) != 0u)) {
        flag_23 = botw::abi::call<u32>(0x027a8064u, this) != 0u;
        botw::abi::call<void>(0x027a80d8u, this, 0u);
        auto* n1 = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        n1->mFlagsB34 = static_cast<u32>(n1->mFlagsB34) & 0xffefffffu;
        auto* n2 = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        n2->mFlagsB34 = static_cast<u32>(n2->mFlagsB34) & 0xfff7ffffu;
        if (botw::abi::call<u32>(0x02b1702cu, rawPtr(mActor)) != 0u)
            botw::abi::call<void>(0x02b16f7cu, rawPtr(mActor));
        actor = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    }

    const bool cond_main = actor->mFlag54 == 1u || static_cast<u32>(actor->mVal1F4) != 0u ||
                           static_cast<u32>(actor->mVal1F0) != 0u;
    if (cond_main && !flag_23) {
        npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        u32 has_bit20 = botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 20u);
        if (has_bit20 != 0u && sub404->mFlagB3 != 0u) {
            botw::abi::call<void>(0x0294c5ccu, actor, 0u);
            void* sub394 = rawPtr(reinterpret_cast<NamedActorView*>(rawPtr(mActor))->mSub394);
            botw::GuestLocal<sead::SafeString> msg_arg;
            void* s1 =
                botw::abi::call<void*>(0x027b04d8u, msg_arg.ptr(), rodataStr<0x1012fb1cu>(""), 0u);
            botw::abi::call<void>(0x0370ee34u, sub394, 0x3bu, s1, 1u);
            botw::abi::call<void>(0x027b04c4u, msg_arg.ptr(), 2u);
            void* cur_actor = rawPtr(mActor);
            if (botw::abi::call<u32>(0x027b08f0u, cur_actor) != 0u)
                botw::abi::call<void>(0x0317f7bcu, botw::abi::call<u32>(0x027b08f0u, cur_actor),
                                      2u);
            void* s2 =
                botw::abi::call<void*>(0x027b04d8u, msg_arg.ptr(), rodataStr<0x1012fb44u>(""), 0u);
            botw::abi::call<void>(0x027a9708u, this, s2, 1u);
            botw::abi::call<void>(0x027b04c4u, msg_arg.ptr(), 2u);
            botw::abi::call<void>(0x027b0590u, fixed_str.ptr(), 0u);
            return;
        }

        const u32 check_60 = botw::abi::call<u32>(0x027b0528u, &sub404->mName60);
        if ((check_60 & 0xffu) != 1u) {
            if (botw::abi::call<u32>(0x027b09ccu, this) != 0u) {
                void* sub394 = rawPtr(reinterpret_cast<NamedActorView*>(rawPtr(mActor))->mSub394);
                botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x20u, 1u, 1u);
                botw::abi::call<void>(0x027a9e60u, this);
                botw::abi::call<void>(0x027b0590u, fixed_str.ptr(), 0u);
                return;
            }
            npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
            has_bit20 = botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 20u);
        } else {
            has_bit20 = botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 20u);
        }

        if (has_bit20 != 0u) {
            if (botw::abi::call<u32>(0x027aa750u, this) != 0u) {
                botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
                auto* n = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
                botw::abi::call<void>(0x027b0548u, &n->mFlagsB34, 19u, 0u);
                botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1u);
                void* sub394 = rawPtr(reinterpret_cast<NamedActorView*>(rawPtr(mActor))->mSub394);
                botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x20u, 0u, 1u);
                botw::abi::call<void>(0x027a9e60u, this);
            } else {
                botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
                auto* n = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
                botw::abi::call<void>(0x027b0548u, &n->mFlagsB34, 20u, 0u);
                botw::abi::call<void>(0x027aa8ccu, this);
            }
            botw::abi::call<void>(0x027b0590u, fixed_str.ptr(), 0u);
            return;
        }

        if (botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 19u) != 0u) {
            botw::abi::call<void>(0x027b0548u, &npc->mFlagsB34, 20u, 0u);
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x027ab61cu, this);
        } else {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
            if (sub404->mFlagB3 != 0u)
                botw::abi::call<void>(0x027ab930u, this);
            else
                botw::abi::call<void>(0x027a9e60u, this);
        }
        botw::abi::call<void>(0x027b0590u, fixed_str.ptr(), 0u);
        return;
    }

    if (isSleepState()) {
        botw::GuestLocal<sead::SafeString> key_fb34(rodataStr<0x1012fb34u>(""));
        if (safeStrEq(safeStrAt(this, 0x108u), key_fb34.ptr())) {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x027a8160u, this, 1u);
        } else {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
            botw::abi::call<void>(0x027a8160u, this, 0u);
        }
        npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        botw::GuestLocal<sead::SafeString> key_fb34_b(rodataStr<0x1012fb34u>(""));
        if (safeStrEq(safeStrAt(this, 0x140u), key_fb34_b.ptr())) {
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00200000u;
        } else {
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & 0xffdfffffu;
        }
        auto* n2 = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        n2->mFlagsB34 = static_cast<u32>(n2->mFlagsB34) | 0x00080000u;

        botw::GuestLocal<sead::SafeString> key_fb28(rodataStr<0x1012fb28u>(""));
        if (safeStrEq(safeStrAt(this, 0x68u), key_fb28.ptr())) {
            if (botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) == 0u)
                botw::abi::call<void>(0x027a80d8u, this, 1u);
        } else {
            auto* n3 = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
            botw::abi::call<void>(0x027b0548u, &n3->mFlagsB34, 21u, 0u);
        }
        void* sub394 = rawPtr(reinterpret_cast<NamedActorView*>(rawPtr(mActor))->mSub394);
        botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x20u, 1u, 1u);
    }

    botw::abi::call<void>(0x027a8210u, this);
    botw::abi::call<void>(0x027a83b4u, this);
    botw::abi::call<void>(0x027a90b4u, this, 0u, 0u);
    botw::abi::call<void>(0x027b0590u, fixed_str.ptr(), 0u);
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
BOTW_EXPORT(0x027ab9d0, &NPCMove::enter_);
BOTW_EXPORT(0x027afd18, &NPCMove::leave_);
BOTW_EXPORT(0x027b0910, &NPCMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b00a4, &NPCMove::loadParams_);
BOTW_EXPORT(0x027b0138, &NPCMove::handleMessage_);

} // namespace uking::ai
