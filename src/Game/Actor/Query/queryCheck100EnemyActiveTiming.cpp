// Verified against Wii U v208.
#include "Game/Actor/Query/queryCheck100EnemyActiveTiming.h"
#include "math/seadVector.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {

template <u32 Function> bool checkHardModeState() {
    return botw::abi::call<u32>(Function, 0) != 0u;
}

bool isPlayingMainField() {
    constexpr u32 kGameScene = 0x1046cd60u;
    constexpr s32 kSceneFrames = 0x78;
    botw::GuestLocal<sead::SafeString> main_field(sead::SafeString::fromGuestAddr(0x1018a294u));
    const auto* stage = botw::abi::call<const sead::SafeString*>(0x02c4fe8cu);
    if (!stage->isEqual(*main_field) ||
        (detail::readField<u32>(detail::readGlobalPtr(kGameScene), kSceneFrames) >> 8) < 2u) {
        return false;
    }
    return !checkHardModeState<0x02e142ccu>() && checkHardModeState<0x02e19434u>() &&
           !checkHardModeState<0x02e195c4u>();
}

} // namespace

s32 Check100EnemyActiveTiming::doQuery() {
    constexpr u32 kPlayerInfo = 0x1046cd00u;
    constexpr u32 kMapAreaMgr = 0x1046d6acu;
    constexpr u32 kZeroVector = 0x10549dd0u;
    constexpr u32 kTrialArea = 0x0e;
    if (!isPlayingMainField())
        return 0;
    botw::GuestLocal<sead::Vector3f> pos(*detail::globalPtr<const sead::Vector3f>(kZeroVector));
    if (botw::abi::call<u32>(0x0314fc14u, detail::readGlobalPtr(kPlayerInfo), pos.ptr()) == 0u)
        return 0;
    auto* area_mgr = detail::readGlobalPtr(kMapAreaMgr);
    const u32 area = botw::abi::call<u32>(0x032af85cu, area_mgr, detail::fieldPtr(area_mgr, 0x114),
                                          static_cast<f32>(pos->x), static_cast<f32>(pos->z));
    return area == kTrialArea ? 2 : 1;
}

BOTW_EXPORT(0x02a43e9c, &Check100EnemyActiveTiming::doQuery);

} // namespace uking::query
