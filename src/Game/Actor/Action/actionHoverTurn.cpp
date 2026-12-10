// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoverTurn.h"

namespace uking::action {

bool HoverTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895f4u, 0x104895f0u, 0x10070644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x10070634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10070624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070604u>>(type);
}

void HoverTurn::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }

void HoverTurn::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x022a0ee4, &HoverTurn::loadParams_);
BOTW_EXPORT(0x022a0ea0, &HoverTurn::calc_);
BOTW_EXPORT(0x022a1110, &HoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
