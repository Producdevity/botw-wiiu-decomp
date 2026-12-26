// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataCopyInt.h"
#include "Game/Actor/gameDataHelpers.h"

namespace uking::action {

void GameDataCopyInt::loadParams_() {
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
}

bool GameDataCopyInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f14u, 0x10488f18u, 0x1005dfe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005dfd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005dfc4u>>(type);
}

bool GameDataCopyInt::oneShot_() {
    constexpr u32 kGetS32 = 0x0320fadcu;
    constexpr u32 kSetS32 = 0x0320400cu;
    if (auto* game_data = actor::getGameDataMgr()) {
        botw::GuestLocal<be<s32>> value(0);
        if (actor::getGameData<kGetS32>(*game_data, value.ptr(), mGameDataIntSrcName_d) &&
            botw::abi::call<u32>(kSetS32, game_data, static_cast<s32>(*value),
                                 &mGameDataIntDstName_d) != 0u) {
            return true;
        }
    }
    detail::setFailed(this);
    mFlags.set(Flag_Changeable);
    return false;
}

BOTW_EXPORT(0x02236a54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02236b68, &GameDataCopyInt::loadParams_);
BOTW_EXPORT(0x02237060, &GameDataCopyInt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02236aa8, &GameDataCopyInt::oneShot_);

} // namespace uking::action
