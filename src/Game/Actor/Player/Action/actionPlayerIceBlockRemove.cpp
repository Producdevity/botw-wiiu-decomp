// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIceBlockRemove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerIceBlockRemove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff60u, 0x10491000u, 0x101d18fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d18ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d18ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d18bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d18acu>>(type);
}

void PlayerIceBlockRemove::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::setFinished(this);
}

BOTW_EXPORT(0x02ca031c, &PlayerIceBlockRemove::calc_);
BOTW_EXPORT(0x02ca061c, &PlayerIceBlockRemove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
