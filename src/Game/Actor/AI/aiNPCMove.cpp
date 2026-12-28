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

bool safeStrEqNoRepeat(sead::SafeString* a, sead::SafeString* b) {
    virtualCall<void>(a, 0x4u, 2);
    const char* pa = a->cstr();
    virtualCall<void>(b, 0x4u, 2);
    const char* pb = b->cstr();
    if (pa == pb)
        return true;
    const u8 term = botw::global_at<u8, 0x10263a00u>();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(pa[i]);
        const u8 c2 = static_cast<u8>(pb[i]);
        if (c1 != c2)
            return false;
        if (c1 == term)
            return true;
    }
    return false;
}

bool isSafeStrEmpty(const sead::SafeString& s) {
    return static_cast<u8>(s.cstr()[0]) == botw::global_at<u8, 0x10263a00u>();
}

s32 boundedStrLen(const char* p) {
    const u8 term = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    if (static_cast<u8>(p[0]) != term) {
        do {
            ++len;
            if (len > 0x80000)
                return 0;
            ++p;
        } while (static_cast<u8>(*p) != term);
    }
    return len;
}

struct FixedSafeString32 {
    gptr<char> mStringTop{};
    gptr<const void> mVtable{};
    be<s32> mBufferSize{};
    char mBuffer[32]{};
};
BOTW_CHECK_SIZE(FixedSafeString32, 0x2c);

void fixedStrCopy(FixedSafeString32* dst_str, sead::SafeString* src_str) {
    virtualCall<void>(src_str, 0x4u, 2);
    char* dst = rawPtr(dst_str->mStringTop);
    const char* src = src_str->cstr();
    if (dst == src)
        return;
    virtualCall<void>(src_str, 0x4u, 2);
    src = src_str->cstr();
    s32 len = boundedStrLen(src);
    const s32 cap = static_cast<s32>(dst_str->mBufferSize);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(0x04004fd0u, dst, src, len, 0u);
    dst[len] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
}

void fixedStrAppend(FixedSafeString32* dst_str, sead::SafeString* src_str) {
    virtualCall<void>(dst_str, 0x4u, 2);
    char* dst = rawPtr(dst_str->mStringTop);
    const s32 cur_len_raw = boundedStrLen(dst);
    const s32 cur_len = cur_len_raw < 0 ? 0 : cur_len_raw;

    virtualCall<void>(src_str, 0x4u, 2);
    const char* src = src_str->cstr();
    s32 add_len = boundedStrLen(src);
    const s32 remain = static_cast<s32>(dst_str->mBufferSize) - cur_len;
    if (add_len >= remain)
        add_len = remain - 1;
    if (add_len <= 0)
        return;
    virtualCall<void>(src_str, 0x4u, 2);
    src = src_str->cstr();
    botw::abi::call<void>(0x04004fd0u, dst + cur_len, src, add_len, 0u);
    if (cur_len + add_len > cur_len_raw)
        dst[cur_len + add_len] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
}

void assignStr(sead::SafeString* dst, const sead::SafeString* src) {
    botw::abi::call<void>(0x030b0cb8u, dst, src);
}

bool isSleepName(ksys::act::ai::Ai* self) {
    botw::GuestLocal<sead::SafeString> cur(botw::abi::call<const char*>(0x030ea5e4u, self));
    botw::GuestLocal<sead::SafeString> s_sleep(rodataStr<0x1012f6d8u>("Sleep"));
    if (safeStrEqNoRepeat(cur.ptr(), s_sleep.ptr()))
        return true;
    botw::GuestLocal<sead::SafeString> cur2(botw::abi::call<const char*>(0x030ea5e4u, self));
    botw::GuestLocal<sead::SafeString> s_sleep2(rodataStr<0x1012f6f0u>("Sleep2"));
    return safeStrEqNoRepeat(cur2.ptr(), s_sleep2.ptr());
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

void NPCMove::copyScheduleConfig_(const void* schedule) {
    for (u32 i = 0; i < 6u; ++i)
        assignStr(&mScheduleStringsA[i], reinterpret_cast<const sead::SafeString*>(
                                             static_cast<const u8*>(schedule) + 0xc0u + i * 8u));
    for (u32 i = 0; i < 14u; ++i)
        mScheduleWords[i] = fieldAt<be<u32>>(schedule, 0xf0u + i * 4u);
    for (u32 i = 0; i < 17u; ++i)
        assignStr(&mScheduleStringsB[i], reinterpret_cast<const sead::SafeString*>(
                                             static_cast<const u8*>(schedule) + 0x128u + i * 8u));
}

void NPCMove::resetScheduleTimers_() {
    mFlag39 = 0u;
    mFloat40 = -1.0f;
    mFloat44 = -1.0f;
    mFloat48 = 0.0f;
    mFloat4C = 16.0f;
    mFloat50 = 16.0f;
    mFloat54 = -1.0f;
}

void NPCMove::initScheduleStrings_(const void* schedule) {
    const char* empty_a = rawPtr(botw::global_at<gptr<const char>, 0x104632a8u>());
    const char* empty_b = rawPtr(botw::global_at<gptr<const char>, 0x104632acu>());

    botw::GuestLocal<sead::SafeString> tmp;
    tmp->mStringTop = isSafeStrEmpty(mScheduleStringsA[0]) ? empty_a : mScheduleStringsA[0].cstr();
    assignStr(&mActiveStr148, tmp.ptr());

    tmp->mStringTop = isSafeStrEmpty(mScheduleStringsA[1]) ? empty_a : mScheduleStringsA[1].cstr();
    assignStr(&mActiveStr150, tmp.ptr());

    const auto* sched_str60 =
        reinterpret_cast<const sead::SafeString*>(static_cast<const u8*>(schedule) + 0x60u);
    if (!isSafeStrEmpty(*sched_str60)) {
        tmp->mStringTop = empty_a;
        assignStr(&mActiveStr148, tmp.ptr());
        assignStr(&mActiveStr150, tmp.ptr());
    }

    botw::GuestLocal<sead::SafeString> s_meeting(rodataStr<0x1012fb14u>("Meeting"));
    botw::GuestLocal<sead::SafeString> cur_copy(botw::abi::call<const char*>(0x030ea5e4u, this));
    if (safeStrEqNoRepeat(cur_copy.ptr(), s_meeting.ptr())) {
        tmp->mStringTop =
            isSafeStrEmpty(mScheduleStringsA[5]) ? empty_b : mScheduleStringsA[5].cstr();
        assignStr(&mActiveStr158, tmp.ptr());
        tmp->mStringTop =
            isSafeStrEmpty(mScheduleStringsA[3]) ? empty_b : mScheduleStringsA[5].cstr();
        assignStr(&mActiveStr160, tmp.ptr());
    } else {
        tmp->mStringTop =
            isSafeStrEmpty(mScheduleStringsA[2]) ? empty_b : mScheduleStringsA[2].cstr();
        assignStr(&mActiveStr158, tmp.ptr());
        tmp->mStringTop =
            isSafeStrEmpty(mScheduleStringsA[3]) ? empty_b : mScheduleStringsA[3].cstr();
        assignStr(&mActiveStr160, tmp.ptr());
    }
    tmp->mStringTop = isSafeStrEmpty(mScheduleStringsA[4]) ? empty_b : mScheduleStringsA[4].cstr();
    assignStr(&mActiveStr168, tmp.ptr());
}

bool NPCMove::checkRainAnchor_(const void* schedule) {
    mHasRainAnchor = 0u;
    botw::GuestLocal<FixedSafeString32> rain_name;
    rain_name->mStringTop = rain_name->mBuffer;
#if BOTW_GUEST_LAYOUT
    rain_name->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    rain_name->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, rain_name.ptr());
#if BOTW_GUEST_LAYOUT
    rain_name->mVtable = gptr<const void>::from_raw(0x1012f708u);
#endif

    botw::GuestLocal<sead::SafeString> s_anchor(rodataStr<0x1012fb3cu>("Anchor"));
    fixedStrCopy(rain_name.ptr(), s_anchor.ptr());
#if BOTW_GUEST_LAYOUT
    rain_name->mVtable = gptr<const void>::from_raw(0x1012f738u);
#endif

    auto* sched_str50 = reinterpret_cast<sead::SafeString*>(
        const_cast<u8*>(static_cast<const u8*>(schedule) + 0x50u));
    botw::GuestLocal<sead::SafeString> s_meeting(rodataStr<0x1012fb14u>("Meeting"));
    if (safeStrEq(sched_str50, s_meeting.ptr())) {
        auto* sched_str70 = reinterpret_cast<sead::SafeString*>(
            const_cast<u8*>(static_cast<const u8*>(schedule) + 0x70u));
        fixedStrAppend(rain_name.ptr(), sched_str70);
    } else {
        fixedStrCopy(rain_name.ptr(), &mDestination_s);
    }

    botw::GuestLocal<sead::SafeString> s_rain(rodataStr<0x1012fb20u>("_Rain"));
    fixedStrAppend(rain_name.ptr(), s_rain.ptr());

    botw::GuestLocal<sead::SafeString> s_empty2(rodataStr<0x1012fb30u>(""));
    const u32 found =
        botw::abi::call<u32>(0x0339a630u, rawPtr(mActor), rain_name.ptr(), s_empty2.ptr(), 0u);
    if (found != 0u)
        mHasRainAnchor = 1u;

    const bool rain_active = botw::abi::call<u32>(0x02b40030u, 1u) != 0u && mHasRainAnchor != 0u;
    const u32 result =
        botw::abi::call<u32>(0x027a7338u, this, mState17C, mState188, rain_active ? 1u : 0u);
    botw::abi::call<void>(0x027b0590u, rain_name.ptr(), 0u);
    return result == 0u;
}

void NPCMove::enterSleeping_(const void* /*schedule*/) {
    if (isSleepName(this)) {
        botw::GuestLocal<sead::SafeString> s_true(rodataStr<0x1012fb34u>("True"));
        if (safeStrEq(&mScheduleStringsB[9], s_true.ptr())) {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x027a8160u, this, 1u);
        } else {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
            botw::abi::call<void>(0x027a8160u, this, 0u);
        }

        auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        if (safeStrEq(&mScheduleStringsB[16], s_true.ptr()))
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00200000u;
        else
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00200000u;

        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00080000u;

        botw::GuestLocal<sead::SafeString> s_sleep(rodataStr<0x1012fb28u>("Sleep"));
        if (safeStrEq(&mScheduleStringsA[2], s_sleep.ptr())) {
            if (botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) == 0u)
                botw::abi::call<void>(0x027a80d8u, this, 1u);
        } else {
            botw::abi::call<void>(0x027b0548u, &npc->mFlagsB34, 21u, 0u);
        }
        void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 1u, 1u);
    }

    botw::abi::call<void>(0x027a8210u, this);
    botw::abi::call<void>(0x027a83b4u, this);
    botw::abi::call<void>(0x027a90b4u, this, 0u, 0u);
}

void NPCMove::enterAwake_(const void* schedule) {
    auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    const bool bit20 = botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 20u) != 0u;
    const u8 flag_b3 = fieldAt<u8>(schedule, 0xb3u);

    if (bit20 && flag_b3 != 0u) {
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
        void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        botw::GuestLocal<sead::SafeString> ss;
        void* sit = botw::abi::call<void*>(0x027b04d8u, ss.ptr(), rodataStr<0x1012fb1cu>("Sit"));
        botw::abi::call<void>(0x0370ee34u, sub394, 59u, sit);
        botw::abi::call<void>(0x027b04c4u, ss.ptr(), 2u);

        if (void* sub38c = botw::abi::call<void*>(0x027b08f0u, rawPtr(mActor))) {
            botw::abi::call<void>(0x0317f7bcu, botw::abi::call<void*>(0x027b08f0u, rawPtr(mActor)),
                                  2u);
            (void)sub38c;
        }

        void* rest = botw::abi::call<void*>(0x027b04d8u, ss.ptr(), rodataStr<0x1012fb44u>("Rest"));
        botw::abi::call<void>(0x027a9708u, this, rest, 1u);
        botw::abi::call<void>(0x027b04c4u, ss.ptr(), 2u);
        return;
    }

    const auto* sched_str60 =
        reinterpret_cast<const sead::SafeString*>(static_cast<const u8*>(schedule) + 0x60u);
    if ((botw::abi::call<u32>(0x027b0528u, sched_str60) == 0u) &&
        botw::abi::call<u32>(0x027b09ccu, this) != 0u && !bit20) {
        void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 1u, 1u);
        botw::abi::call<void>(0x027a9e60u, this);
        return;
    }

    if (bit20) {
        if (botw::abi::call<u32>(0x027aa750u, this) != 0u) {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
            botw::abi::call<void>(0x027b0548u, &npc->mFlagsB34, 19u, 0u);
            botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1u);
            void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
            botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 0u, 1u);
            botw::abi::call<void>(0x027a9e60u, this);
        } else {
            botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x027b0548u, &npc->mFlagsB34, 20u, 0u);
            botw::abi::call<void>(0x027aa8ccu, this);
        }
        return;
    }

    if (botw::abi::call<u32>(0x027b0574u, &npc->mFlagsB34, 19u) != 0u) {
        botw::abi::call<void>(0x027b0548u, &npc->mFlagsB34, 20u, 0u);
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
        botw::abi::call<void>(0x027ab61cu, this);
        return;
    }

    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
    if (flag_b3 != 0u)
        botw::abi::call<void>(0x027ab930u, this);
    else
        botw::abi::call<void>(0x027a9e60u, this);
}

namespace {

struct MoveParamPackBuf {
    u8 entries[52 * 32]{};
    be<s32> count{};
};

struct MoveMtx34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(MoveMtx34, 0x30);

struct MoveMemberFnPtr {
    be<u32> words[2]{};
};
BOTW_CHECK_SIZE(MoveMemberFnPtr, 0x08);

constexpr f32 kMoveEps = 1.1920928955078125e-07f;

void copyMoveVec3Raw(sead::Vector3f& dst, const void* src) {
    fieldAt<be<u32>>(&dst, 0x0u) = fieldAt<be<u32>>(src, 0x0u);
    fieldAt<be<u32>>(&dst, 0x4u) = fieldAt<be<u32>>(src, 0x4u);
    fieldAt<be<u32>>(&dst, 0x8u) = fieldAt<be<u32>>(src, 0x8u);
}

void copyMoveActorPos(sead::Vector3f& dst, const void* actor) {
    dst.x = fieldAt<be<f32>>(actor, 0x204u);
    dst.y = fieldAt<be<f32>>(actor, 0x214u);
    dst.z = fieldAt<be<f32>>(actor, 0x224u);
}

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, const char* guest_name) {
    return aiIsCurrentChildRaw(self, guest_name);
}

const char* currentAsName(const void* actor) {
    void* sub394 = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
    auto* ptr = botw::abi::call<const sead::SafeString*>(0x0370e458u, sub394, 0u, 0u);
    return ptr->cstr();
}

bool isCurrentAsEqual(const void* actor, const char* expected_guest_str) {
    void* sub394 = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
    auto* as_str = botw::abi::call<sead::SafeString*>(0x0370e458u, sub394, 0u, 0u);
    botw::GuestLocal<sead::SafeString> expected(expected_guest_str);
    virtualCall<void>(as_str, 0x4u, 2);
    virtualCall<void>(as_str, 0x4u, 2);
    const char* pa = as_str->cstr();
    virtualCall<void>(expected.ptr(), 0x4u, 2);
    const char* pb = expected->cstr();
    if (pa == pb)
        return true;
    const u8 term = botw::global_at<u8, 0x10263a00u>();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(pa[i]);
        const u8 c2 = static_cast<u8>(pb[i]);
        if (c1 != c2)
            return false;
        if (c1 == term)
            return true;
    }
    return false;
}

bool registerMoveCallback(const void* actor) {
    void* sub394 = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
    botw::GuestLocal<MoveMemberFnPtr> cb;
    cb->words[0] = botw::global_at<be<u32>, 0x1012f6c4u>();
    cb->words[1] = botw::global_at<be<u32>, 0x1012f6c8u>();
    return botw::abi::call<u32>(0x0370f324u, sub394, 22u, 0u, 0u, 0u, cb.ptr(), 1u) != 0u;
}

} // namespace

void NPCMove::resetMoveAnimIfNeeded_() {
    if (mFlag3A == 0u)
        return;
    mFlag3A = 0u;
    botw::abi::call<void>(0x027a87d8u, this, 1u, 0u);
    botw::abi::call<void>(0x027a8c50u, this, 1u, 0u);
    botw::abi::call<void>(0x027a8210u, this);
}

void NPCMove::updateRainTransition_() {
    if (mHasRainAnchor == 0u) {
        if (mFlag39 != 0u) {
            mFlag39 = 0u;
            botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fc98u>("OpenDoor"), 1u, 2u,
                                  0u);
        }
        return;
    }

    const u32 is_raining = botw::abi::call<u32>(0x02b40030u, 1u);
    if (is_raining != 0u) {
        if (mFlag38 == 0u) {
            const bool active = isCurrentChildNamed(this, rodataStr<0x1012fbacu>("移動")) ||
                                isCurrentChildNamed(this, rodataStr<0x1012fbb4u>("減速")) ||
                                isCurrentChildNamed(this, rodataStr<0x1012fc2cu>("アンカー接近")) ||
                                isCurrentChildNamed(this, rodataStr<0x1012fc40u>("振り返る")) ||
                                isCurrentChildNamed(this, rodataStr<0x1012fbbcu>("到着")) ||
                                isCurrentChildNamed(this, rodataStr<0x1012fc50u>("うろつく"));
            if (active) {
                botw::abi::call<void>(0x027a7338u, this, mState17C, mState188, 1u);
                botw::abi::call<void>(0x027a8730u, this, 0u, 1u);
                const char* empty_a = rawPtr(botw::global_at<gptr<const char>, 0x104632a8u>());
                botw::GuestLocal<sead::SafeString> tmp;
                tmp->mStringTop =
                    isSafeStrEmpty(mScheduleStringsA[0]) ? empty_a : mScheduleStringsA[0].cstr();
                assignStr(&mActiveStr148, tmp.ptr());
                tmp->mStringTop =
                    isSafeStrEmpty(mScheduleStringsA[1]) ? empty_a : mScheduleStringsA[1].cstr();
                assignStr(&mActiveStr150, tmp.ptr());
                botw::abi::call<void>(0x027a9e60u, this);
            }
            mFlag38 = static_cast<u8>(is_raining);
        } else {
            mFlag38 = static_cast<u8>(is_raining);
            if (mFlag39 != 0u) {
                mFlag39 = 0u;
                botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fc98u>("OpenDoor"), 1u, 2u,
                                      0u);
            }
            return;
        }
    } else {
        if (mFlag38 != 0u) {
            const bool active =
                isCurrentChildNamed(this, rodataStr<0x1012fc60u>("雨宿り地点に移動")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fbb4u>("減速")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fc2cu>("アンカー接近")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fc40u>("振り返る")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fc7cu>("雨宿り地点に到着")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fc50u>("うろつく"));
            if (active) {
                botw::abi::call<void>(0x027a7338u, this, mState17C, mState188, 0u);
                botw::abi::call<void>(0x027a8730u, this, 0u, 1u);
                const char* empty_a = rawPtr(botw::global_at<gptr<const char>, 0x104632a8u>());
                botw::GuestLocal<sead::SafeString> tmp;
                tmp->mStringTop =
                    isSafeStrEmpty(mScheduleStringsA[0]) ? empty_a : mScheduleStringsA[0].cstr();
                assignStr(&mActiveStr148, tmp.ptr());
                tmp->mStringTop =
                    isSafeStrEmpty(mScheduleStringsA[1]) ? empty_a : mScheduleStringsA[1].cstr();
                assignStr(&mActiveStr150, tmp.ptr());
                botw::abi::call<void>(0x027a9e60u, this);
            }
            mFlag38 = static_cast<u8>(is_raining);
        } else {
            mFlag38 = static_cast<u8>(is_raining);
            if (mFlag39 != 0u) {
                mFlag39 = 0u;
                botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fc98u>("OpenDoor"), 1u, 2u,
                                      0u);
            }
            return;
        }
    }

    if (mFlag39 != 0u) {
        mFlag39 = 0u;
        botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fc98u>("OpenDoor"), 1u, 2u, 0u);
    }
}

void NPCMove::changeToDecelOrMove_(f32 dist) {
    botw::GuestLocal<MoveParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027b0760u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x1012fc04u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), mState17C, pos_key.ptr(), -1);

    botw::GuestLocal<sead::SafeString> saved_as(currentAsName(rawPtr(mActor)));
    const bool has_callback = registerMoveCallback(rawPtr(mActor));

    const bool use_rain_flag = (mFlag38 != 0u && mHasRainAnchor != 0u);
    sead::SafeString* flag_str = use_rain_flag ? &mScheduleStringsB[1] : &mScheduleStringsB[0];
    botw::GuestLocal<sead::SafeString> s_true(rodataStr<0x1012fbc4u>("True"));
    const bool is_true = safeStrEq(flag_str, s_true.ptr());

    botw::GuestLocal<sead::SafeString> as_name(has_callback ? saved_as->cstr()
                                                            : rodataStr<0x1012fcb4u>("Move_End"));
    if (is_true) {
        if (dist > 0.5f) {
            mFlag37 = 1u;
            assignStr(as_name.ptr(), saved_as.ptr());
        } else {
            mFlag37 = 0u;
        }
        if (botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) == 0u) {
            botw::GuestLocal<sead::SafeString> s_walk(rodataStr<0x1012fbccu>("Walk"));
            assignStr(as_name.ptr(), s_walk.ptr());
        }
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012fbd4u>("ASName"));
        virtualCall<void>(as_name.ptr(), 0x4u, 2);
        botw::abi::call<void>(0x030ec604u, pack.ptr(), as_name->cstr(), key.ptr(), 0u, -1);
        aiChangeChildRaw(this, rodataStr<0x1012fc2cu>("アンカー接近"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    } else {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012fcc0u>("DynASKeyName"));
        virtualCall<void>(as_name.ptr(), 0x4u, 2);
        botw::abi::call<void>(0x030ec604u, pack.ptr(), as_name->cstr(), key.ptr(), 0u, -1);
        aiChangeChildRaw(this, rodataStr<0x1012fbb4u>("減速"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    }
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027b07fcu, 0u, 0u);
}

void NPCMove::handleApproachTarget_() {
    if (mFlag3A != 0u) {
        if (botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) != 0u ||
            aiIsChildFinished(vcallGetCurrentChild())) {
            mFlag3A = 0u;
            botw::abi::call<void>(0x027a87d8u, this, 1u, mFlag38);
            botw::abi::call<void>(0x027a8c50u, this, 1u, 0u);
            botw::abi::call<void>(0x027a8210u, this);
        }
    }

    if (aiIsChildFinished(vcallGetCurrentChild())) {
        botw::GuestLocal<sead::Vector3f> actor_pos;
        copyMoveActorPos(*actor_pos.ptr(), rawPtr(mActor));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), mState17C);
        changeToDecelOrMove_(dist);
        return;
    }

    if (!aiIsChildFailed(vcallGetCurrentChild()))
        return;
    botw::abi::call<void>(0x027ad098u, this);
}

void NPCMove::handleMoving_() {
    void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    if (isCurrentAsEqual(rawPtr(mActor), rodataStr<0x1012fcb4u>("Move_End"))) {
        if (botw::abi::call<u32>(0x0370e3bcu, sub394, 0u, 0u) == 0u &&
            botw::abi::call<u32>(0x0370e3f4u, sub394, 0u, 0u, 0.0f) == 0u) {
            return;
        }
    } else if (botw::abi::call<u32>(0x0370e3f4u, sub394, 0u, 0u, 0.0f) == 0u) {
        return;
    }
    botw::abi::call<void>(0x027a9b3cu, this, mState188);
}

void NPCMove::handleDecelerating_() {
    botw::GuestLocal<sead::Vector3f> actor_pos;
    copyMoveActorPos(*actor_pos.ptr(), rawPtr(mActor));
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), mState17C);

    if (mFlag37 != 0u && dist < 0.5f) {
        if (botw::abi::call<u32>(0x02b66890u, mState17C,
                                 static_cast<u8*>(static_cast<void*>(rawPtr(mActor))) + 0x1f8u,
                                 0.0872664601f) != 0u) {
            mFlag37 = 0u;
            botw::GuestLocal<MoveMemberFnPtr> cb;
            cb->words[0] = botw::global_at<be<u32>, 0x1012f6c4u>();
            cb->words[1] = botw::global_at<be<u32>, 0x1012f6c8u>();
            void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
            if (botw::abi::call<u32>(0x0370f324u, sub394, 22u, 0u, 0u, 0u, cb.ptr(), 1u) == 0u) {
                virtualCall<void>(&mMoveEndASName_s, 0x4u, 2);
                botw::abi::call<void>(0x037b8798u, this, mMoveEndASName_s.cstr(), 1u, 0u, 0u);
            }
        }
    }

    void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    if (isCurrentAsEqual(rawPtr(mActor), rodataStr<0x1012fcb4u>("Move_End")) &&
        botw::abi::call<u32>(0x0370e3bcu, sub394, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fbccu>("Walk"), 1u, 0u, 0u);
    }

    if (aiIsChildFinished(vcallGetCurrentChild())) {
        botw::abi::call<void>(0x027a9b3cu, this, mState188);
        return;
    }
    if (aiIsChildFailed(vcallGetCurrentChild())) {
        botw::abi::call<void>(0x027ad098u, this);
        return;
    }
    if (dist > 3.5f)
        botw::abi::call<void>(0x027a9e60u, this);
}

void NPCMove::handleWaitAtDestination_(const void* schedule) {
    botw::GuestLocal<sead::Vector3f> player_pos;
    copyMoveVec3Raw(*player_pos.ptr(), botw::abi::call<const void*>(0x02b62a40u));

    const bool use_rain_str = (mFlag38 != 0u && mHasRainAnchor != 0u);
    sead::SafeString* target_str = use_rain_str ? &mScheduleStringsB[13] : &mScheduleStringsB[10];
    botw::GuestLocal<sead::SafeString> target_copy(target_str->cstr());
    const bool in_range = botw::abi::call<u32>(0x027ad164u, this) != 0u;

    auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    if (in_range) {
        botw::abi::call<void>(0x027a8730u, this, 0u, 0u);
        npc->mValB80 = 0u;
        if (fieldAt<u8>(schedule, 0xb3u) != 0u)
            botw::abi::call<void>(0x027ab930u, this);
        else
            botw::abi::call<void>(0x027a9e60u, this);
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fc40u>("振り返る"))) {
        auto* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            if (mFlag35 != 0u || mFlag36 != 0u || static_cast<u32>(npc->mValB80) == 2u)
                botw::abi::call<void>(0x027a90b4u, this, 1u, 0u);
            else
                botw::abi::call<void>(0x027a90b4u, this, 0u,
                                      botw::abi::call<u32>(0x027a8210u, this));
        }
    }

    botw::GuestLocal<sead::Vector3f> actor_pos;
    copyMoveActorPos(*actor_pos.ptr(), rawPtr(mActor));
    const f32 player_dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), player_pos.ptr());
    const f32 range = static_cast<f32>(static_cast<s32>(mScheduleWords[13]));

    botw::GuestLocal<sead::SafeString> s_turn(rodataStr<0x1012fbdcu>("Turn"));
    botw::GuestLocal<sead::SafeString> s_quit(rodataStr<0x1012fbe4u>("Quit"));

    if (player_dist < range && mFlag35 == 0u) {
        if (safeStrEq(target_copy.ptr(), s_turn.ptr())) {
            mFlag35 = 1u;
            botw::GuestLocal<sead::Vector3f> turn_pos;
            botw::abi::call<void>(0x027a9ce8u, turn_pos.ptr(), this);
            botw::abi::call<void>(0x027a9b3cu, this, turn_pos.ptr());
        } else if (safeStrEq(target_copy.ptr(), s_quit.ptr())) {
            mFlag35 = 1u;
            botw::abi::call<void>(0x027a90b4u, this, 1u, 0u);
        }
    }

    npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    const bool skip_to_sleep =
        (static_cast<s32>(npc->mValB80) <= 0 && mFlag35 == 0u && mFlag36 == 0u);
    if (!skip_to_sleep) {
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x02000000u;
        botw::abi::call<void>(0x037924b4u, &mFloat40);

        bool do_turn = true;
        if (static_cast<s32>(npc->mValB80) != 2 || static_cast<f32>(mFloat40) > kMoveEps) {
            if (!safeStrEq(target_copy.ptr(), s_turn.ptr()) && mFlag36 == 0u)
                do_turn = false;
        }
        if (do_turn) {
            const bool in_state =
                isCurrentChildNamed(this, rodataStr<0x1012fbbcu>("到着")) ||
                isCurrentChildNamed(this, rodataStr<0x1012fc7cu>("雨宿り地点に到着"));
            if (in_state &&
                botw::abi::call<u32>(0x02b66890u, player_pos.ptr(),
                                     static_cast<u8*>(static_cast<void*>(rawPtr(mActor))) + 0x1f8u,
                                     1.39626336f) == 0u) {
                botw::GuestLocal<sead::Vector3f> turn_pos;
                botw::abi::call<void>(0x027a9ce8u, turn_pos.ptr(), this);
                botw::abi::call<void>(0x027a9b3cu, this, turn_pos.ptr());
            }
        }

        bool facing_away = false;
        if (mFlag36 != 0u) {
            botw::GuestLocal<MoveMtx34> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), mState188);
            botw::GuestLocal<sead::Vector3f> forward;
            copyMoveVec3Raw(*forward.ptr(), &botw::global_at<sead::Vector3f, 0x10549df4u>());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), forward.ptr(), forward.ptr());
            botw::GuestLocal<sead::Vector3f> self_pos;
            copyMoveActorPos(*self_pos.ptr(), rawPtr(mActor));
            const f32 cone = static_cast<f32>(mFloat3C) * 0.0174532924f;
            facing_away = botw::abi::call<u32>(0x02b66774u, player_pos.ptr(), self_pos.ptr(),
                                               forward.ptr(), cone) == 0u;
        }

        f32 leave_dist = 5.0f;
        if (static_cast<s32>(npc->mValB80) <= 0)
            leave_dist = static_cast<f32>(static_cast<s32>(mScheduleWords[13])) + 5.0f;

        copyMoveActorPos(*actor_pos.ptr(), rawPtr(mActor));
        const f32 cur_dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), player_pos.ptr());
        const bool timer_expired = static_cast<s32>(npc->mValB80) > 0 &&
                                   botw::abi::call<u32>(0x0379253cu, &mFloat40, 0.0f) != 0u;
        const bool leave_wait = (cur_dist > leave_dist) || timer_expired || facing_away;
        if (leave_wait) {
            if (isSleepName(this)) {
                botw::GuestLocal<sead::SafeString> s_true(rodataStr<0x1012fbc4u>("True"));
                if (safeStrEq(&mScheduleStringsB[9], s_true.ptr())) {
                    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
                    botw::abi::call<void>(0x027a8160u, this, 1u);
                }
            }
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00100000u;
            npc->mValB80 = 0u;
            mFlag35 = 0u;
            mFlag36 = 0u;
            mFloat3C = 0.0f;
            botw::abi::call<void>(0x027a9b3cu, this, mState188);
        }
    }

    if (!isSleepName(this))
        return;
    if ((static_cast<u32>(npc->mFlagsB34) & 0x00100000u) != 0u)
        return;
    if (botw::abi::call<u32>(0x027ad3f0u, this) == 0u)
        return;
    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
    botw::abi::call<void>(0x027a8160u, this, 0u);
    npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00100000u;
    npc->mValB80 = 1u;
    if (fieldAt<u8>(schedule, 0xb3u) != 0u) {
        if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu)))
            botw::abi::call<void>(0x0317f7bcu, sub38c, 2u);
        void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        botw::GuestLocal<sead::SafeString> sit(rodataStr<0x1012fba0u>("Sit"));
        botw::abi::call<void>(0x0370ee34u, sub394, 59u, sit.ptr(), 1u);
    }
    void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 1u, 1u);
    botw::abi::call<void>(0x027ab61cu, this);
}

void NPCMove::handleOpenDoor_() {
    if (mFlag3A != 0u && botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) != 0u)
        resetMoveAnimIfNeeded_();
    if (!aiIsChildFailed(vcallGetCurrentChild()))
        return;
    botw::abi::call<void>(0x027a8730u, this, 0u, 0u);
    reinterpret_cast<NpcObjView*>(rawPtr(mNpc))->mValB80 = 0u;
    botw::abi::call<void>(0x027a9850u, this);
}

void NPCMove::handleArrived_() {
    if (mFlag3A != 0u && (botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) == 0u ||
                          aiIsChildFinished(vcallGetCurrentChild()))) {
        resetMoveAnimIfNeeded_();
    }
    if (aiIsChildFinished(vcallGetCurrentChild())) {
        resetMoveAnimIfNeeded_();
        botw::abi::call<void>(0x027a9708u, this, &mActiveStr168, 0u);
        return;
    }
    if (!aiIsChildFailed(vcallGetCurrentChild()))
        return;
    botw::abi::call<void>(0x027ad098u, this);
}

void NPCMove::handleWakeFromBed_() {
    if (botw::abi::call<u32>(0x027ad664u, this) == 0u) {
        if (botw::abi::call<u32>(0x027ad758u, this) != 0u)
            botw::abi::call<void>(0x027ab67cu, this);
        return;
    }

    botw::abi::call<void>(0x027a83b4u, this);
    if (isSleepName(this)) {
        auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        botw::GuestLocal<sead::SafeString> s_true(rodataStr<0x1012fbc4u>("True"));
        if (safeStrEq(&mScheduleStringsB[16], s_true.ptr()))
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00200000u;
        else
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00200000u;

        botw::GuestLocal<sead::SafeString> s_sleep(rodataStr<0x1012fba4u>("Sleep"));
        if (safeStrEq(&mScheduleStringsA[2], s_sleep.ptr())) {
            if (botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) == 0u)
                botw::abi::call<void>(0x027a80d8u, this, 1u);
        } else {
            npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00200000u;
        }
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00100000u;
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x00080000u;
    }
    botw::abi::call<void>(0x027a90b4u, this, 0u, 0u);
}

void NPCMove::handleStandUp_(const void* schedule) {
    if (!aiIsChildFinished(vcallGetCurrentChild()))
        return;

    auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
    if ((static_cast<u32>(npc->mFlagsB34) & 0x00100000u) != 0u) {
        if (fieldAt<u8>(schedule, 0xb3u) != 0u) {
            botw::GuestLocal<sead::SafeString> rest(rodataStr<0x1012fbecu>("Rest"));
            botw::abi::call<void>(0x027a9708u, this, rest.ptr(), 1u);
            return;
        }
        botw::abi::call<void>(0x027a90b4u, this, 1u, 0u);
        return;
    }

    if (botw::abi::call<u32>(0x027aa750u, this) != 0u) {
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00080000u;
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1u);
        void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 0u, 1u);
        botw::abi::call<void>(0x027a9e60u, this);
        return;
    }
    botw::abi::call<void>(0x027aa8ccu, this);
}

void NPCMove::handleGetUp_() {
    void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    if (botw::abi::call<u32>(0x0370e3bcu, sub394, 0u, 0u) == 0u)
        return;

    if (botw::abi::call<u32>(0x02b1702cu, rawPtr(mActor)) != 0u)
        botw::abi::call<void>(0x02b16f7cu, rawPtr(mActor));

    bool finish_getup = true;
    if (botw::abi::call<u32>(0x0370f0d8u, sub394, 66u, 31u) != 0u) {
        if (!isCurrentAsEqual(rawPtr(mActor), rodataStr<0x1012fc1cu>("Sleep_GetupEd")))
            finish_getup = false;
    }

    if (finish_getup) {
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
        auto* npc = reinterpret_cast<NpcObjView*>(rawPtr(mNpc));
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) & ~0x00080000u;
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x03713120u, sub394, 66u, 32u, 0u, 1u);
        botw::abi::call<void>(0x027a9e60u, this);
        return;
    }

    if (botw::abi::call<u32>(0x02c1b6c0u, rawPtr(mActor), 0u) == 0u)
        return;
    botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012fc1cu>("Sleep_GetupEd"), 0u, 0u, 0u);
}

void NPCMove::handleRainMove_(const void* schedule) {
    if (aiIsChildFinished(vcallGetCurrentChild())) {
        if (fieldAt<u8>(schedule, 0xb3u) != 0u)
            botw::abi::call<void>(0x027ab930u, this);
        else
            botw::abi::call<void>(0x027a9e60u, this);
        return;
    }
    if (!aiIsChildFailed(vcallGetCurrentChild()))
        return;
    aiChangeChildRaw(this, rodataStr<0x1012fbf4u>("何もしない"));
}

void NPCMove::calc_() {
    if (static_cast<f32>(mFloat4C) > kMoveEps)
        botw::abi::call<void>(0x037924b4u, &mFloat4C);

    auto* av = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    void* schedule = rawPtr(av->mSub404);
    const u32 ok3796 = botw::abi::call<u32>(0x037966a8u, rawPtr(mActor));
    const u32 slot44 = virtualCall<u32>(rawPtr(mActor), 0xe8u, 44u);
    if (rawPtr(mNpc) == nullptr || schedule == nullptr || ok3796 == 0u || slot44 == 0u)
        return;

    updateRainTransition_();

    const bool is_nav = isCurrentChildNamed(this, rodataStr<0x1012fbacu>("移動")) ||
                        isCurrentChildNamed(this, rodataStr<0x1012fc60u>("雨宿り地点に移動")) ||
                        isCurrentChildNamed(this, rodataStr<0x1012fca4u>("近傍移動"));
    if (is_nav)
        botw::abi::call<void>(0x027acfc0u, this);
    else
        botw::abi::call<void>(0x0379c1b4u, rawPtr(mActor), 52u, 0u);

    if (isCurrentChildNamed(this, rodataStr<0x1012fbacu>("移動")) ||
        isCurrentChildNamed(this, rodataStr<0x1012fc60u>("雨宿り地点に移動"))) {
        handleApproachTarget_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fbb4u>("減速"))) {
        handleMoving_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fc2cu>("アンカー接近"))) {
        handleDecelerating_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fbbcu>("到着")) ||
               isCurrentChildNamed(this, rodataStr<0x1012fc7cu>("雨宿り地点に到着")) ||
               isCurrentChildNamed(this, rodataStr<0x1012fc40u>("振り返る"))) {
        handleWaitAtDestination_(schedule);
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fc50u>("うろつく"))) {
        handleOpenDoor_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fca4u>("近傍移動"))) {
        handleArrived_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fcd0u>("遷移待機"))) {
        handleWakeFromBed_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fce0u>("身体を起こす"))) {
        handleStandUp_(schedule);
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fcf4u>("ベッドから起きる")) ||
               isCurrentChildNamed(this, rodataStr<0x1012fc10u>("起きる"))) {
        handleGetUp_();
    } else if (isCurrentChildNamed(this, rodataStr<0x1012fd10u>("一時停止"))) {
        handleRainMove_(schedule);
    } else {
        aiIsCurrentChildRaw(this, rodataStr<0x1012fbf4u>("何もしない"));
    }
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
BOTW_EXPORT(0x027ad810, &NPCMove::calc_);
BOTW_EXPORT(0x027afd18, &NPCMove::leave_);
BOTW_EXPORT(0x027b0910, &NPCMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b00a4, &NPCMove::loadParams_);
BOTW_EXPORT(0x027b0138, &NPCMove::handleMessage_);

} // namespace uking::ai
