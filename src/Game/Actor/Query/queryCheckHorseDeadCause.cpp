// Verified against Wii U v208.
#include "Game/Actor/Query/queryCheckHorseDeadCause.h"
#include "Game/Actor/gameDataHelpers.h"

namespace uking::query {

s32 CheckHorseDeadCause::doQuery() {
    constexpr u32 kGetInt = 0x0320fadcu;
    constexpr u32 kGetIntFromArray = 0x0320fe64u;
    constexpr u32 kCauseOfNoHorse = 7;
    const auto* game_data = actor::getGameDataMgr();
    if (game_data == nullptr)
        return 0;

    botw::GuestLocal<be<s32>> horse_index(-1);
    botw::GuestLocal<sead::SafeString> index_name(sead::SafeString::fromGuestAddr(0x10190ae4u));
    if (!actor::getGameData<kGetInt>(*game_data, horse_index.ptr(), *index_name) ||
        *horse_index == -1) {
        return 0;
    }

    botw::GuestLocal<be<u32>> packed_cause(0u);
    botw::GuestLocal<sead::SafeString> cause_name(sead::SafeString::fromGuestAddr(0x10190af8u));
    if (botw::abi::call<u32>(kGetIntFromArray, game_data->getBuffer(), packed_cause.ptr(),
                             cause_name.ptr(), static_cast<s32>(*horse_index),
                             game_data->mCheckPermissions, 1) == 0u) {
        return 0;
    }
    if ((*packed_cause & 0xffffu) == kCauseOfNoHorse)
        return 4;
    const u32 cause = *packed_cause >> 16;
    return cause >= 1 && cause <= 3 ? static_cast<s32>(cause) : 0;
}

BOTW_EXPORT(0x02a63e84, &CheckHorseDeadCause::doQuery);

} // namespace uking::query
