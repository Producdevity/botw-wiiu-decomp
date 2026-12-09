// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStorePlayerPosAndRotate.h"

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

BOTW_EXPORT(0x024025b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02402768, &StorePlayerPosAndRotate::loadParams_);
BOTW_EXPORT(0x02402e88, &StorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
