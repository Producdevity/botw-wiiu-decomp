// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindParentAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BindParentAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a20u, 0x10487a24u, 0x10025e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10025e68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025e38u>>(type);
}

void BindParentAction::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this);
    getStaticParam(&mASName_s, "ASName");
}

void BindParentAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x10c);
    if (res_1 != 0) {
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x02118a10, &BindParentAction::calc_);
BOTW_EXPORT(0x021189bc, &BindParentAction::loadParams_);
BOTW_EXPORT(0x02118c40, &BindParentAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
