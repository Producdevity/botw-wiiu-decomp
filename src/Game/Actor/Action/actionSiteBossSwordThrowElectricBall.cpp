// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordThrowElectricBall.h"

namespace uking::action {

bool SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a81cu, 0x1048a818u, 0x100a5f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a814u, 0x1048a810u, 0x100a5f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5eecu>>(type);
}

void SiteBossSwordThrowElectricBall::loadParams_() {
    botw::abi::call<void>(0x023e6234u, this);
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
}

bool SiteBossSwordThrowElectricBall::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this);
}

BOTW_EXPORT(0x023e5458, &SiteBossSwordThrowElectricBall::isFinished);
BOTW_EXPORT(0x023e4fe4, &SiteBossSwordThrowElectricBall::loadParams_);
BOTW_EXPORT(0x023e546c, &SiteBossSwordThrowElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
