// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoverTurn.h"

#include "Game/Actor/Action/actionCommon.h"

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

void HoverTurn::leave_() {
    botw::abi::call<void>(0x02438dfcu, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x6c), res_1);
}

BOTW_EXPORT(0x022a0ea4, &HoverTurn::leave_);
BOTW_EXPORT(0x022a0ee4, &HoverTurn::loadParams_);
BOTW_EXPORT(0x022a0ea0, &HoverTurn::calc_);
BOTW_EXPORT(0x022a1110, &HoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
