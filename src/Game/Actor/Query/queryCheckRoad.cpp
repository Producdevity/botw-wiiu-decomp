// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRoad.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorRoadView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x450);
    gptr<void> mRoadController;
};
BOTW_CHECK_OFFSET(ActorRoadView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorRoadView, mRoadController, 0x53c);

struct SafeStringRaw {
    gptr<const char> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
#endif
} // namespace

s32 CheckRoad::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10194e0cu;
    }

    auto* actor = reinterpret_cast<ActorRoadView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;

    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return 0;

    auto* ctrl = static_cast<void*>(actor->mRoadController);
    if (!ctrl)
        return 0;

    if (botw::abi::call<s32>(0x033a5e98u, ctrl) == 0)
        return 0;

    auto* road = botw::abi::call<void*>(0x033a6bccu, ctrl);
    if (!road)
        return 0;

    botw::GuestLocal<SafeStringRaw> cur_road;
    cur_road->mStringTop = *botw::guest_to_host<gptr<const char>>(0x10549fecu);
    cur_road->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);

    if (botw::abi::call<const char*>(0x0314eeb8u, road) != nullptr) {
        const char* road_name = botw::abi::call<const char*>(0x0314eeb8u, road);
        botw::GuestLocal<SafeStringRaw> tmp;
        tmp->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(road_name));
        tmp->mVtable = gptr<const be<u32>>::from_raw(0x10263910u);
        botw::abi::call<void>(0x030b0cb8u, cur_road.ptr(), tmp.ptr());
    }

    const u32 assure1 = static_cast<u32>(cur_road->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(assure1, cur_road.ptr());
    const u32 assure2 = static_cast<u32>(cur_road->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(assure2, cur_road.ptr());

    auto* target_str = reinterpret_cast<SafeStringRaw*>(&mRoadId);
    const u32 assure3 = static_cast<u32>(target_str->mVtable[0x1cu / 4u]);
    botw::abi::call<void>(assure3, target_str);

    const char* lhs = static_cast<const char*>(cur_road->mStringTop);
    const char* rhs = static_cast<const char*>(target_str->mStringTop);
    if (lhs == rhs)
        return 1;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        if (lhs[i] != rhs[i])
            return 0;
        if (lhs[i] == '\0')
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckRoad::loadParams() { getDynamicParam(&mRoadId, "RoadId"); }

void CheckRoad::loadParams(const evfl::QueryArg& arg) { loadString(arg.param_accessor, "RoadId"); }

BOTW_EXPORT(0x02a76744, &CheckRoad::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a768fc, void (CheckRoad::*)(const evfl::QueryArg&),
                     &CheckRoad::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a76940, void (CheckRoad::*)(), &CheckRoad::loadParams);

} // namespace uking::query
