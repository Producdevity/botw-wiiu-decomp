// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPouchAddStockNum.h"

namespace uking::action {

void OpenPouchAddStockNum::loadParams_() { getDynamicParam(&mType_d, "Type"); }

bool OpenPouchAddStockNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a04cu, 0x1048a050u, 0x1008d1a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d188u>>(type);
}

BOTW_EXPORT(0x0235532c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023554b4, &OpenPouchAddStockNum::loadParams_);
BOTW_EXPORT(0x02355aa4, &OpenPouchAddStockNum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
