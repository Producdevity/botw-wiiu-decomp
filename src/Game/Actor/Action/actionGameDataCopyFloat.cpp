// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataCopyFloat.h"
#include "Game/Actor/gameDataHelpers.h"

namespace uking::action {

void GameDataCopyFloat::loadParams_() {
    getDynamicParam(&mGameDataFloatSrcName_d, "GameDataFloatSrcName");
    getDynamicParam(&mGameDataFloatDstName_d, "GameDataFloatDstName");
}

bool GameDataCopyFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f0cu, 0x10488f10u, 0x1005de80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005de70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005de60u>>(type);
}

bool GameDataCopyFloat::oneShot_() {
    constexpr u32 kGetF32 = 0x0320fb40u;
    constexpr u32 kSetF32 = 0x032040f0u;
    if (auto* game_data = actor::getGameDataMgr()) {
        botw::GuestLocal<be<f32>> value(0.0f);
        if (actor::getGameData<kGetF32>(*game_data, value.ptr(), mGameDataFloatSrcName_d) &&
            botw::abi::call<u32>(kSetF32, game_data, &mGameDataFloatDstName_d,
                                 static_cast<f32>(*value)) != 0u) {
            return true;
        }
    }
    detail::setFailed(this);
    mFlags.set(Flag_Changeable);
    return false;
}

BOTW_EXPORT(0x022362c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022363dc, &GameDataCopyFloat::loadParams_);
BOTW_EXPORT(0x022368d4, &GameDataCopyFloat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02236318, &GameDataCopyFloat::oneShot_);

} // namespace uking::action
