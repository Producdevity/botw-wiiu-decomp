// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrent.h"

namespace uking::action {

void AscendingCurrent::loadParams_() { getStaticParam(&mWindSpeed_s, "WindSpeed"); }

bool AscendingCurrent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1001d40cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d3fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d3ecu>>(type);
}

bool AscendingCurrent::hasUpdateForPreDeleteCb() { return true; }

void AscendingCurrent::calc_() {
    botw::abi::call<void>(0x020ea974u, this);
    botw::abi::call<void>(0x020eafccu, this);
}

BOTW_EXPORT(0x020eb100, &AscendingCurrent::calc_);
BOTW_EXPORT(0x020eb244, &AscendingCurrent::loadParams_);
BOTW_EXPORT(0x020eb3e0, &AscendingCurrent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020eb798, &AscendingCurrent::hasUpdateForPreDeleteCb);

} // namespace uking::action
