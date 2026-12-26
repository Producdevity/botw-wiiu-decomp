// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStorePlayerPosAndRotate.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void StorePlayerPosAndRotate::loadParams_() {
    getDynamicParam(&mGameDataVec3fPlayerPos_d, "GameDataVec3fPlayerPos");
    getDynamicParam(&mGameDataFloatPlayerDirectionY_d, "GameDataFloatPlayerDirectionY");
}

bool StorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9c8u, 0x1048a9ccu, 0x100aa9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa9a0u>>(type);
}

bool StorePlayerPosAndRotate::oneShot_() {
    constexpr u32 kGameDataMgr = 0x1046d5b0u;
    constexpr u32 kGetMtx = 0x030e3a9cu;
    constexpr u32 kSetVec3f = 0x032043b4u;
    constexpr u32 kSetFloat = 0x032040f0u;
    constexpr u32 kAtan2 = 0x04210e90u;
    actor::ActorAccess player;
    botw::abi::call<void>(0x02d41c94u, player.ptr());
    if (!player.hasProc())
        return false;
    botw::GuestLocal<sead::Vector3f> pos(
        actor::getTranslation(*botw::abi::call<const actor::Mtx34*>(kGetMtx, player.ptr())));
    const bool is_pos_stored = botw::abi::call<u32>(kSetVec3f, detail::readGlobalPtr(kGameDataMgr),
                                                    pos.ptr(), &mGameDataVec3fPlayerPos_d) != 0u;
    const auto& mtx = *botw::abi::call<const actor::Mtx34*>(kGetMtx, player.ptr());
    const f32 direction =
        botw::abi::call<f32>(kAtan2, static_cast<f32>(mtx[0][2]), static_cast<f32>(mtx[2][2]));
    const bool is_direction_stored =
        botw::abi::call<u32>(kSetFloat, detail::readGlobalPtr(kGameDataMgr), direction,
                             &mGameDataFloatPlayerDirectionY_d) != 0u;
    return is_pos_stored && is_direction_stored;
}

BOTW_EXPORT(0x024025b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02402768, &StorePlayerPosAndRotate::loadParams_);
BOTW_EXPORT(0x02402e88, &StorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02402608, &StorePlayerPosAndRotate::oneShot_);

} // namespace uking::action
