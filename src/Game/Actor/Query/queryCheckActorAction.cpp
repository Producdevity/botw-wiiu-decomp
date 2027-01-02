// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckActorAction.h"

#include "KingSystem/ActorSystem/AI/aiRootAi.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kActionNameCopyVtable = 0x1018a330u;
constexpr u32 kActionNameVtable = 0x1018a360u;
constexpr u32 kActorRttiGuard = 0x104868f4u;
constexpr u32 kActorRttiSlot = 0x104868f8u;
constexpr u32 kActorRttiTypeInfo = 0x1018a3b8u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kAssureTerminationImpl = 0x030b0fbcu;
constexpr u32 kReplaceStringImpl = 0x030b1314u;
constexpr u32 kIsDemoRootAIActive = 0x0315aeb8u;
constexpr u32 kBlockMove = 0x04004fd0u;
constexpr u32 kDestroySafeString = 0x02a46700u;
constexpr u32 kConstructSafeString = 0x02a46714u;
constexpr u32 kSafeStringInclude = 0x02a46764u;
constexpr u32 kSafeStringReplace = 0x02a46920u;
constexpr u32 kDestroyFixedSafeString = 0x02a46a08u;

constexpr u32 kMoveReplaceTable = 0x10463858u;
constexpr u32 kArriveReplaceTable = 0x10463848u;

constexpr u32 kStrMeeting = 0x1018a650u;
constexpr u32 kStrSlashArrive = 0x1018a658u;
constexpr u32 kStrSleep = 0x1018a660u;
constexpr u32 kStrArrive = 0x1018a668u;
constexpr u32 kStrMove = 0x1018a670u;
constexpr u32 kStrTerror = 0x1018a678u;
constexpr u32 kStrSlashWakeUp = 0x1018a680u;
constexpr u32 kStrSlashTransitionWait = 0x1018a694u;
constexpr u32 kStrSlashTurnAround = 0x1018a6a4u;
constexpr u32 kStrTransitionWait = 0x1018a6b4u;
constexpr u32 kStrWakeUp = 0x1018a6c4u;
constexpr u32 kStrTurnAround = 0x1018a6d8u;

constexpr u32 kFlagSleeping = 0x00080000u;
constexpr u32 kFlagTransitionWait = 0x00100000u;

struct ActionInfoView {
    BOTW_PAD(0x00, 0x50);
    sead::SafeString mSubActionName;
};
BOTW_CHECK_OFFSET(ActionInfoView, mSubActionName, 0x50);

struct ActorActionView {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x0ec, 0x2a4);
    gptr<ksys::act::ai::RootAi> mRootAi;
    BOTW_PAD(0x394, 0x070);
    gptr<ActionInfoView> mActionInfo;
    BOTW_PAD(0x408, 0x30c);
    sead::SafeString mActionNameOverride;
    BOTW_PAD(0x71c, 0x1cc);
    be<s32> mActionSubState;
    BOTW_PAD(0x8ec, 0x248);
    be<u32> mActionFlags;
};
BOTW_CHECK_OFFSET(ActorActionView, mVtable, 0x0e8);
BOTW_CHECK_OFFSET(ActorActionView, mRootAi, 0x390);
BOTW_CHECK_OFFSET(ActorActionView, mActionInfo, 0x404);
BOTW_CHECK_OFFSET(ActorActionView, mActionNameOverride, 0x714);
BOTW_CHECK_OFFSET(ActorActionView, mActionSubState, 0x8e8);
BOTW_CHECK_OFFSET(ActorActionView, mActionFlags, 0xb34);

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

bool containsString(const sead::SafeString& haystack, const sead::SafeString& needle, u8 nul) {
    const s32 hay_len = calcSafeStringLength(haystack, nul);
    const s32 needle_len = calcSafeStringLength(needle, nul);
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
        needle.callAssureTermination();
        if (slice_raw == needle.mStringTop.raw())
            return true;
        if (needle_len <= 0)
            return true;

        const char* const lhs = slice->cstr();
        const char* const rhs = needle.cstr();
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

bool containsLiteral(const sead::SafeString& haystack, u32 literal_addr, u8 nul) {
    botw::GuestLocal<sead::SafeString> needle(makeGuestSafeString(literal_addr));
    return containsString(haystack, *needle.ptr(), nul);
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

void initFixedString64(sead::FixedSafeString<64>& str) {
    str.mStringTop = str.mBuffer;
    str.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    str.mBufferSize = 64;
    botw::abi::call<void>(kAssureTerminationImpl, &str);
}

void readCurrentAction(sead::FixedSafeString<64>& out, ActorActionView* actor, u8 nul) {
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

void destroyLocalFixedString(sead::FixedSafeString<64>& str) {
    botw::abi::call<void>(kDestroyFixedSafeString, &str, 0u);
}

bool tryMatchReplaceTable(sead::FixedSafeString<64>& action_name,
                          const sead::FixedSafeString<64>& cur_action, u32 table_addr, s32 pairs) {
    for (s32 i = 0; i < pairs; ++i) {
        const u32 from_addr = static_cast<u32>(
            *botw::guest_to_host<const be<u32>>(table_addr + static_cast<u32>(i) * 4u));
        const u32 to_addr = static_cast<u32>(
            *botw::guest_to_host<const be<u32>>(table_addr + static_cast<u32>(i + 1) * 4u));
        botw::GuestLocal<sead::SafeString> from_str;
        botw::GuestLocal<sead::SafeString> to_str;
        auto* const from_ptr = botw::abi::call<sead::SafeString*>(
            kConstructSafeString, from_str.ptr(), botw::guest_to_host<const char>(from_addr), 0u);
        auto* const to_ptr = botw::abi::call<sead::SafeString*>(
            kConstructSafeString, to_str.ptr(), botw::guest_to_host<const char>(to_addr), 0u);
        botw::abi::call<void>(kSafeStringReplace, &action_name, from_ptr, to_ptr);
        botw::abi::call<void>(kDestroySafeString, to_str.ptr(), 2u);
        botw::abi::call<void>(kDestroySafeString, from_str.ptr(), 2u);
        if (botw::abi::call<s32>(kSafeStringInclude, &cur_action, &action_name) != 0)
            return true;
    }
    return false;
}
#endif
} // namespace

s32 CheckActorAction::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<64>> action_name;
    initFixedString64(*action_name.ptr());
    action_name->mVtable = gptr<const void>::from_raw(kActionNameCopyVtable);
    const u8 nul = guestNullChar();
    copySafeString(*action_name.ptr(), mActionName, nul);
    action_name->mVtable = gptr<const void>::from_raw(kActionNameVtable);

    auto* const guard = botw::guest_to_host<be<u32>>(kActorRttiGuard);
    auto* const rtti = botw::guest_to_host<be<u32>>(kActorRttiSlot);
    auto* const actor = reinterpret_cast<ActorActionView*>(mActor.get());
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = kActorRttiTypeInfo;
    }

    if (!actor || botw::abi::call<s32>(static_cast<u32>(actor->mVtable[3]), actor, rtti) == 0) {
        destroyLocalFixedString(*action_name.ptr());
        return 0;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> cur_action;
    initFixedString64(*cur_action.ptr());
    cur_action->mBuffer[0] = static_cast<char>(nul);
    cur_action->mVtable = gptr<const void>::from_raw(kActionNameVtable);
    readCurrentAction(*cur_action.ptr(), actor, nul);

    if ((static_cast<u32>(actor->mActionFlags) & kFlagTransitionWait) != 0u) {
        if (containsLiteral(*cur_action.ptr(), kStrSlashTransitionWait, nul)) {
            replaceWithLiterals(*cur_action.ptr(), kStrTransitionWait, kStrArrive, nul);
        } else if (containsLiteral(*cur_action.ptr(), kStrSlashWakeUp, nul)) {
            replaceWithLiterals(*cur_action.ptr(), kStrWakeUp, kStrArrive, nul);
        }
    }

    if (containsLiteral(*cur_action.ptr(), kStrMeeting, nul)) {
        auto* const info = reinterpret_cast<ActorActionView*>(mActor.get())->mActionInfo.get();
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

    if ((static_cast<u32>(actor->mActionFlags) & kFlagSleeping) != 0u &&
        !containsLiteral(*cur_action.ptr(), kStrSleep, nul)) {
        return 0;
    }

    if (containsLiteral(*action_name.ptr(), kStrTerror, nul) &&
        static_cast<s32>(actor->mActionSubState) > 0) {
        return 1;
    }

    action_name->callAssureTermination();
    botw::GuestLocal<sead::SafeString> action_name_view(
        makeGuestSafeString(action_name->mStringTop.raw()));
    if (containsString(*cur_action.ptr(), *action_name_view.ptr(), nul)) {
        destroyLocalFixedString(*cur_action.ptr());
        destroyLocalFixedString(*action_name.ptr());
        return 1;
    }

    botw::GuestLocal<sead::SafeString> move_str(makeGuestSafeString(kStrMove));
    const bool has_move = containsString(*action_name.ptr(), *move_str.ptr(), nul);
    botw::abi::call<void>(kDestroySafeString, move_str.ptr(), 2u);

    s32 result = 0;
    if (has_move) {
        if (tryMatchReplaceTable(*action_name.ptr(), *cur_action.ptr(), kMoveReplaceTable, 6))
            result = 1;
    } else {
        botw::GuestLocal<sead::SafeString> arrive_tmp;
        auto* const arrive_ptr =
            botw::abi::call<sead::SafeString*>(kConstructSafeString, arrive_tmp.ptr(),
                                               botw::guest_to_host<const char>(kStrArrive), 0u);
        const bool has_arrive =
            botw::abi::call<s32>(kSafeStringInclude, action_name.ptr(), arrive_ptr) != 0;
        botw::abi::call<void>(kDestroySafeString, arrive_tmp.ptr(), 2u);
        if (has_arrive &&
            tryMatchReplaceTable(*action_name.ptr(), *cur_action.ptr(), kArriveReplaceTable, 3) &&
            static_cast<s32>(actor->mActionSubState) < 3) {
            result = 1;
        }
    }

    destroyLocalFixedString(*cur_action.ptr());
    destroyLocalFixedString(*action_name.ptr());
    return result;
#else
    return 0;
#endif
}

void CheckActorAction::loadParams() { getDynamicParam(&mActionName, "ActionName"); }

void CheckActorAction::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActionName");
}

BOTW_EXPORT(0x02a44894, &CheckActorAction::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a45f64, void (CheckActorAction::*)(const evfl::QueryArg&),
                     &CheckActorAction::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a45fa8, void (CheckActorAction::*)(), &CheckActorAction::loadParams);

} // namespace uking::query
