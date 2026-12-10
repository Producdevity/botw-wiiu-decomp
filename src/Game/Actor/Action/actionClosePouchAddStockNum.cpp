// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionClosePouchAddStockNum.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ClosePouchAddStockNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cd8u, 0x10487cdcu, 0x1002cb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cb20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cb10u>>(type);
}

void ClosePouchAddStockNum::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

BOTW_EXPORT(0x021469bc, &ClosePouchAddStockNum::enter_);
BOTW_EXPORT(0x02146960, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02146dd8, &ClosePouchAddStockNum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
