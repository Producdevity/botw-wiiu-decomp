// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerState.h"

#include "Game/Actor/actorHelpers.h"

namespace uking::query {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kPlayerInfoMgr = 0x10463f38u;
constexpr u32 kWorldStateMgr = 0x1046378cu;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kAcquirePlayer = 0x02d41c94u;
constexpr u32 kGetPlayerActor = 0x02d49824u;
constexpr u32 kGetPlayerSubMgr = 0x02d49828u;
constexpr u32 kGetASName = 0x0370e458u;
constexpr u32 kGetMountedActor = 0x0378af4cu;
constexpr u32 kGetActorProc = 0x030e13c4u;
constexpr u32 kCheckState16 = 0x0351a774u;
constexpr u32 kCheckDualPartsFlag = 0x02c1b7bcu;

constexpr u32 kState21PrefixStr = 0x10193abcu;
constexpr u32 kState21MatchAStr = 0x10193ac4u;
constexpr u32 kState21MatchBStr = 0x10193adcu;
constexpr u32 kState23MatchStr = 0x10193ad0u;
constexpr u32 kState26SearchStr = 0x10193aecu;

constexpr u32 kStateCheckFns[] = {
    0x02d3e248u, // 0
    0x02d3e344u, // 1
    0x02d3f130u, // 2
    0x02d40f64u, // 3
    0x02d3be6cu, // 4
    0x02d3ef30u, // 5
    0x02d40d64u, // 6
    0x02d40e60u, // 7
    0x02d41068u, // 8
    0x02d41258u, // 9
    0x02d41160u, // 10
    0u,          // 11 (9 || 10)
    0x02d3e838u, // 12
    0x02d3da10u, // 13
    0x02d3f434u, // 14
    0x02d3fa64u, // 15
    0u,          // 16
    0x02d3c8a0u, // 17
    0x02d3e14cu, // 18
    0x02d3c4f8u, // 19
    0x02d3f748u, // 20
};

constexpr actor::RuntimeType kMountedActorType{0x10485cd8u, 0x10485cdcu, 0x101938c0u};

bool checkPlayerFlag(u32 fn_addr) {
    actor::ActorAccess player;
    botw::abi::call<void>(kAcquirePlayer, player.ptr());
    return botw::abi::call<u32>(fn_addr, player.ptr()) != 0u;
}

bool startsWithBytes(const char* str, const char* prefix, u8 terminator) {
    const auto* s = reinterpret_cast<const u8*>(str);
    const auto* p = reinterpret_cast<const u8*>(prefix);
    while (*p != terminator) {
        if (*s != *p)
            return false;
        ++s;
        ++p;
    }
    return true;
}

bool checkDualPartsPlayerState(u32 flag_index) {
    void* sub_mgr = botw::abi::call<void*>(kGetPlayerSubMgr,
                                           actor::detail::readGlobalPtr<void>(kPlayerInfoMgr));
    if (sub_mgr != nullptr)
        return botw::abi::call<u32>(kCheckDualPartsFlag, sub_mgr, flag_index) != 0u;
    return checkPlayerFlag(kStateCheckFns[4]);
}
#endif

} // namespace

s32 CheckPlayerState::doQuery() {
#if BOTW_GUEST_LAYOUT
    const s32 state = *mPlayerState;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
        return checkPlayerFlag(kStateCheckFns[state]) ? 1 : 0;
    case 11:
        return (checkPlayerFlag(kStateCheckFns[9]) || checkPlayerFlag(kStateCheckFns[10])) ? 1 : 0;
    case 16: {
        const u32 base = actor::detail::readGlobal<u32>(kWorldStateMgr);
        if (base + 0x14u == 0u)
            return 0;
        return botw::abi::call<u32>(kCheckState16) != 0u ? 1 : 0;
    }
    case 21: {
        if (checkPlayerFlag(0x02d3ec34u))
            return 1;
        auto* player = botw::abi::call<actor::ActorView*>(
            kGetPlayerActor, actor::detail::readGlobalPtr<void>(kPlayerInfoMgr));
        if (player == nullptr)
            return 0;
        const auto* as_name = botw::abi::call<const sead::SafeString*>(
            kGetASName, actor::detail::ptrOf(player->mASList), 0u, 0u);
        const u8 nul = *botw::guest_to_host<const u8>(kEmptyCharAddr);
        const char* prefix = botw::guest_to_host<const char>(kState21PrefixStr);
        if (startsWithBytes(as_name->mStringTop, prefix, nul))
            return 1;
        botw::GuestLocal<sead::SafeString> match_a(
            sead::SafeString::fromGuestAddr(kState21MatchAStr));
        if (as_name->isEqual(*match_a))
            return 1;
        botw::GuestLocal<sead::SafeString> match_b(
            sead::SafeString::fromGuestAddr(kState21MatchBStr));
        return as_name->isEqual(*match_b) ? 1 : 0;
    }
    case 22: {
        actor::ActorAccess actor;
        auto* mgr = actor::detail::readGlobalPtr<u8>(kPlayerInfoMgr);
        const auto& link = *reinterpret_cast<const actor::ProcLink*>(mgr + 0x40u);
        actor.acquire<kMountedActorType>(link);
        void* proc = botw::abi::call<void*>(kGetActorProc, actor.ptr());
        if (proc == nullptr)
            return 0;
        const u32 flags = static_cast<u32>(*reinterpret_cast<const be<u32>*>(proc));
        return (flags & 0x4u) != 0u ? 1 : 0;
    }
    case 23: {
        auto* player = botw::abi::call<actor::ActorView*>(
            kGetPlayerActor, actor::detail::readGlobalPtr<void>(kPlayerInfoMgr));
        if (player == nullptr)
            return 0;
        botw::GuestLocal<sead::SafeString> match(sead::SafeString::fromGuestAddr(kState23MatchStr));
        const auto* as_name = botw::abi::call<const sead::SafeString*>(
            kGetASName, actor::detail::ptrOf(player->mASList), 0u, 0u);
        return as_name->isEqual(*match) ? 1 : 0;
    }
    case 24:
        return checkPlayerFlag(0x02d3e440u) ? 1 : 0;
    case 25:
        return checkPlayerFlag(0x02d3c62cu) ? 1 : 0;
    case 26: {
        auto* player = botw::abi::call<actor::ActorView*>(
            kGetPlayerActor, actor::detail::readGlobalPtr<void>(kPlayerInfoMgr));
        if (player == nullptr)
            return 0;
        void* mounted = botw::abi::call<void*>(kGetMountedActor, player);
        auto* actor = actor::dynamicCast<actor::ActorView, kMountedActorType>(mounted);
        if (actor == nullptr)
            return 0;
        botw::GuestLocal<sead::SafeString> pattern(
            sead::SafeString::fromGuestAddr(kState26SearchStr));
        const auto* actor_name =
            reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(actor) + 0x04u);
        return actor_name->findIndex(*pattern) != -1 ? 1 : 0;
    }
    case 27:
        return checkDualPartsPlayerState(0u) ? 1 : 0;
    case 28:
        return checkDualPartsPlayerState(1u) ? 1 : 0;
    default:
        return 0;
    }
#else
    return 0;
#endif
}

void CheckPlayerState::loadParams() { getDynamicParam(&mPlayerState, "PlayerState"); }

void CheckPlayerState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerState");
}

BOTW_EXPORT(0x02a70a10, &CheckPlayerState::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a71694, void (CheckPlayerState::*)(const evfl::QueryArg&),
                     &CheckPlayerState::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a716d8, void (CheckPlayerState::*)(), &CheckPlayerState::loadParams);

} // namespace uking::query
