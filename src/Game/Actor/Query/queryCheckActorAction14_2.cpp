// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckActorAction14_2.h"

#include "KingSystem/ActorSystem/AI/aiRootAi.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kActionNameVtable = 0x1018ab84u;
constexpr u32 kActorRttiGuard = 0x104868f4u;
constexpr u32 kActorRttiSlot = 0x104868f8u;
constexpr u32 kActorRttiTypeInfo = 0x1018abdcu;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kAssureTerminationImpl = 0x030b0fbcu;
constexpr u32 kReplaceStringImpl = 0x030b1314u;
constexpr u32 kIsDemoRootAIActive = 0x0315aeb8u;
constexpr u32 kBlockMove = 0x04004fd0u;
constexpr u32 kMatchAction = 0x02b40070u;
constexpr u32 kCheckActionArrival = 0x02b40524u;

constexpr u32 kStrMeeting = 0x1018add8u;
constexpr u32 kStrSlashArrive = 0x1018ade0u;
constexpr u32 kStrAction6 = 0x1018ade8u;
constexpr u32 kStrAction7 = 0x1018adf0u;
constexpr u32 kStrAction8 = 0x1018adf8u;
constexpr u32 kStrAction9 = 0x1018ae00u;
constexpr u32 kStrSleep = 0x1018ae08u;
constexpr u32 kStrArrive = 0x1018ae10u;
constexpr u32 kStrMove = 0x1018ae18u;
constexpr u32 kStrSleep2 = 0x1018ae20u;
constexpr u32 kStrWander2Prefix = 0x1018ae28u;
constexpr u32 kStrSlashWakeUp = 0x1018ae40u;
constexpr u32 kStrSlashTurnAround = 0x1018ae54u;
constexpr u32 kStrWakeUp = 0x1018ae64u;
constexpr u32 kStrTurnAround = 0x1018ae78u;
constexpr u32 kStrAction10 = 0x1018ae88u;

constexpr u32 kFlagSleeping = 0x00080000u;
constexpr u32 kFlagTransitionWait = 0x00100000u;

struct Action14InfoView {
    BOTW_PAD(0x00, 0x50);
    sead::SafeString mSubActionName;
    BOTW_PAD(0x58, 0x08);
    gptr<const char> mCustomActionName;
};
BOTW_CHECK_OFFSET(Action14InfoView, mSubActionName, 0x50);
BOTW_CHECK_OFFSET(Action14InfoView, mCustomActionName, 0x60);

struct ActorAction14View {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x0ec, 0x2a4);
    gptr<ksys::act::ai::RootAi> mRootAi;
    BOTW_PAD(0x394, 0x070);
    gptr<Action14InfoView> mActionInfo;
    BOTW_PAD(0x408, 0x30c);
    sead::SafeString mActionNameOverride;
    BOTW_PAD(0x71c, 0x1cc);
    be<s32> mActionSubState;
    BOTW_PAD(0x8ec, 0x248);
    be<u32> mActionFlags;
};
BOTW_CHECK_OFFSET(ActorAction14View, mVtable, 0x0e8);
BOTW_CHECK_OFFSET(ActorAction14View, mRootAi, 0x390);
BOTW_CHECK_OFFSET(ActorAction14View, mActionInfo, 0x404);
BOTW_CHECK_OFFSET(ActorAction14View, mActionNameOverride, 0x714);
BOTW_CHECK_OFFSET(ActorAction14View, mActionSubState, 0x8e8);
BOTW_CHECK_OFFSET(ActorAction14View, mActionFlags, 0xb34);

inline u8 guestNullChar() { return *botw::guest_to_host<const u8>(kNullCharAddr); }

s32 calcLengthWithNull(const char* str, u8 nul) {
    s32 len = 0;
    while (static_cast<u8>(str[len]) != nul) {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
    }
    return len;
}

s32 calcSafeStringLength(const sead::SafeString& str, u8 nul) {
    str.callAssureTermination();
    return calcLengthWithNull(str.cstr(), nul);
}

void copySafeString(sead::FixedSafeString<64>& dst, const sead::SafeString& src, u8 nul) {
    const u32 dst_raw = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_raw = src.mStringTop.raw();
    if (dst_raw == src_raw)
        return;
    src.callAssureTermination();
    s32 len = calcLengthWithNull(src.cstr(), nul);
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    char* const dst_buf = botw::guest_to_host<char>(dst_raw);
    botw::abi::call<void>(kBlockMove, dst_buf, botw::guest_to_host<const char>(src_raw),
                          static_cast<u32>(len), 0u);
    dst_buf[len] = static_cast<char>(nul);
}

sead::SafeString makeGuestSafeString(u32 str_addr) {
    sead::SafeString s(sead::SafeString::NoInitTag{});
    s.mStringTop = gptr<const char>::from_raw(str_addr);
    s.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    return s;
}

bool containsLiteral(const sead::SafeString& haystack, u32 literal_addr, u8 nul) {
    botw::GuestLocal<sead::SafeString> needle(makeGuestSafeString(literal_addr));
    const s32 hay_len = calcSafeStringLength(haystack, nul);
    const s32 needle_len = calcSafeStringLength(*needle.ptr(), nul);
    const s32 max_pos = hay_len - needle_len;
    if (max_pos < 0)
        return false;

    for (s32 i = 0; i <= max_pos; ++i) {
        botw::GuestLocal<sead::SafeString> slice;
        slice->mStringTop = gptr<const char>::from_raw(haystack.mStringTop.raw() + i);
        slice->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        slice->callAssureTermination();
        slice->callAssureTermination();
        const u32 slice_raw = slice->mStringTop.raw();
        needle->callAssureTermination();
        if (slice_raw == needle->mStringTop.raw())
            return true;
        if (needle_len <= 0)
            return true;

        const char* const lhs = slice->cstr();
        const char* const rhs = needle->cstr();
        bool matched = true;
        for (s32 j = 0; j < needle_len; ++j) {
            const u8 c = static_cast<u8>(lhs[j]);
            if (c != static_cast<u8>(rhs[j])) {
                matched = false;
                break;
            }
            if (c == nul)
                break;
        }
        if (matched)
            return true;
    }
    return false;
}

void replaceWithStrings(sead::FixedSafeString<64>& dst, const sead::SafeString& target,
                        const sead::SafeString& replacement, u8 nul) {
    botw::GuestLocal<u8> replaced(0u);
    dst.callAssureTermination();
    const u32 saved_raw = dst.mStringTop.raw();
    const s32 len = calcSafeStringLength(dst, nul);
    botw::abi::call<void>(kReplaceStringImpl, const_cast<char*>(dst.cstr()), 0u,
                          static_cast<u32>(static_cast<s32>(dst.mBufferSize)),
                          botw::guest_to_host<const char>(saved_raw), static_cast<u32>(len),
                          &target, &replacement, replaced.ptr());
}

void replaceWithLiterals(sead::FixedSafeString<64>& dst, u32 target_addr, u32 replacement_addr,
                         u8 nul) {
    botw::GuestLocal<sead::SafeString> target(makeGuestSafeString(target_addr));
    botw::GuestLocal<sead::SafeString> replacement(makeGuestSafeString(replacement_addr));
    replaceWithStrings(dst, *target.ptr(), *replacement.ptr(), nul);
}

bool isEqualLiteral(const sead::SafeString& str, u32 literal_addr, u8 nul) {
    botw::GuestLocal<sead::SafeString> other(makeGuestSafeString(literal_addr));
    str.callAssureTermination();
    str.callAssureTermination();
    const u32 lhs_raw = str.mStringTop.raw();
    other->callAssureTermination();
    if (lhs_raw == other->mStringTop.raw())
        return true;

    const char* const lhs = str.cstr();
    const char* const rhs = other->cstr();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 c = static_cast<u8>(lhs[i]);
        if (c != static_cast<u8>(rhs[i]))
            return false;
        if (c == nul)
            return true;
    }
    return false;
}

void initFixedString64(sead::FixedSafeString<64>& str, u8 nul) {
    str.mStringTop = str.mBuffer;
    str.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    str.mBufferSize = 64;
    botw::abi::call<void>(kAssureTerminationImpl, &str);
    str.mBuffer[0] = static_cast<char>(nul);
    str.mVtable = gptr<const void>::from_raw(kActionNameVtable);
}

void readCurrentAction(sead::FixedSafeString<64>& out, ActorAction14View* actor, u8 nul) {
    if (static_cast<u8>(actor->mActionNameOverride.cstr()[0]) != nul) {
        copySafeString(out, actor->mActionNameOverride, nul);
        return;
    }
    auto* const root_ai = actor->mRootAi.get();
    // Call via ABI so isolated single-TU mutation builds observe the same call boundary as PPC.
    const bool is_demo = botw::abi::call<bool>(kIsDemoRootAIActive, root_ai);
    auto* const cur_root = actor->mRootAi.get();
    const u32 vtable = cur_root->mVtable.raw();
    if (is_demo) {
        const u32 fn = *botw::guest_to_host<const be<u32>>(vtable + 0xfcu);
        botw::abi::call<void>(fn, cur_root, &out);
    } else {
        const u32 fn = *botw::guest_to_host<const be<u32>>(vtable + 0xacu);
        botw::abi::call<void>(fn, cur_root, &out, 0);
    }
}

bool matchActionLabel(const sead::FixedSafeString<64>& cur_action, u32 label_addr, u32 has_custom) {
    botw::GuestLocal<sead::SafeString> label(makeGuestSafeString(label_addr));
    return botw::abi::call<s32>(kMatchAction, &cur_action, label.ptr(), has_custom) != 0;
}

bool checkArrivalLabel(const sead::FixedSafeString<64>& cur_action, u32 label_addr) {
    botw::GuestLocal<sead::SafeString> label(makeGuestSafeString(label_addr));
    return botw::abi::call<s32>(kCheckActionArrival, &cur_action, label.ptr(), 0u) != 0;
}
#endif
} // namespace

s32 CheckActorAction14_2::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* const guard = botw::guest_to_host<be<u32>>(kActorRttiGuard);
    auto* const rtti = botw::guest_to_host<be<u32>>(kActorRttiSlot);
    auto* const actor = reinterpret_cast<ActorAction14View*>(mActor.get());
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = kActorRttiTypeInfo;
    }

    if (!actor || botw::abi::call<s32>(static_cast<u32>(actor->mVtable[3]), actor, rtti) == 0)
        return 0;

    const u8 nul = guestNullChar();
    botw::GuestLocal<sead::FixedSafeString<64>> cur_action;
    initFixedString64(*cur_action.ptr(), nul);
    readCurrentAction(*cur_action.ptr(), actor, nul);

    if ((static_cast<u32>(actor->mActionFlags) & kFlagSleeping) != 0u &&
        !containsLiteral(*cur_action.ptr(), kStrSleep, nul)) {
        return 13;
    }

    if ((static_cast<u32>(actor->mActionFlags) & kFlagTransitionWait) != 0u) {
        if (containsLiteral(*cur_action.ptr(), kStrSlashWakeUp, nul)) {
            replaceWithLiterals(*cur_action.ptr(), kStrWakeUp, kStrArrive, nul);
        } else if (containsLiteral(*cur_action.ptr(), kStrSlashWakeUp, nul)) {
            // Wii U v208 repeats the wake-up check on the miss path.
            replaceWithLiterals(*cur_action.ptr(), kStrWakeUp, kStrArrive, nul);
        }
    }

    if (containsLiteral(*cur_action.ptr(), kStrMeeting, nul)) {
        auto* const info = reinterpret_cast<ActorAction14View*>(mActor.get())->mActionInfo.get();
        if (info && !isEqualLiteral(info->mSubActionName, kStrMeeting, nul)) {
            botw::GuestLocal<sead::SafeString> meeting(makeGuestSafeString(kStrMeeting));
            replaceWithStrings(*cur_action.ptr(), *meeting.ptr(), info->mSubActionName, nul);
            if (containsLiteral(*cur_action.ptr(), kStrSlashArrive, nul)) {
                replaceWithLiterals(*cur_action.ptr(), kStrArrive, kStrMove, nul);
            } else if (containsLiteral(*cur_action.ptr(), kStrSlashTurnAround, nul)) {
                replaceWithLiterals(*cur_action.ptr(), kStrTurnAround, kStrMove, nul);
            }
        }
    }

    auto* const info = actor->mActionInfo.get();
    const u32 has_custom =
        (info && static_cast<u8>(info->mCustomActionName.get()[0]) != nul) ? 1u : 0u;
    const bool is_high_state = static_cast<s32>(actor->mActionSubState) >= 3;

    constexpr u32 kLabels[6] = {
        kStrAction6, kStrAction7, kStrAction8, kStrAction9, kStrAction10, kStrSleep2,
    };
    for (s32 i = 0; i < 6; ++i) {
        if (matchActionLabel(*cur_action.ptr(), kLabels[i], has_custom))
            return i * 2;
        if (checkArrivalLabel(*cur_action.ptr(), kLabels[i]))
            return is_high_state ? (i * 2) : (i * 2 + 1);
    }

    return containsLiteral(*cur_action.ptr(), kStrWander2Prefix, nul) ? 12 : 13;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a48a90, &CheckActorAction14_2::doQuery);

} // namespace uking::query
