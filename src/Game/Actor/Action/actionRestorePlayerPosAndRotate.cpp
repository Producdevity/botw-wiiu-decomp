// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRestorePlayerPosAndRotate.h"

namespace uking::action {

void RestorePlayerPosAndRotate::loadParams_() {
    getDynamicParam(&mGameDataVec3fPlayerPos_d, "GameDataVec3fPlayerPos");
    getDynamicParam(&mGameDataFloatPlayerDirectionY_d, "GameDataFloatPlayerDirectionY");
}

bool RestorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a338u, 0x1048a33cu, 0x10095e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095decu>>(type);
}

BOTW_EXPORT(0x0238917c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023893b0, &RestorePlayerPosAndRotate::loadParams_);
BOTW_EXPORT(0x02389ad0, &RestorePlayerPosAndRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
