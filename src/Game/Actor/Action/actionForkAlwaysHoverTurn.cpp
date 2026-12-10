// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysHoverTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkAlwaysHoverTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048880cu, 0x10488810u, 0x1004b758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488804u, 0x10488808u, 0x1004b748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1004b738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b718u>>(type);
}

bool ForkAlwaysHoverTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7090u, this, heap);
}
void ForkAlwaysHoverTurn::calc_() { botw::abi::tail_call<void>(0x021e7098u, this); }
void ForkAlwaysHoverTurn::loadParams_() { botw::abi::tail_call<void>(0x021e70a0u, this); }

void ForkAlwaysHoverTurn::leave_() {
    botw::abi::call<void>(0x021e709cu, this);
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0x80), detail::ptrOf(mActor));
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x80), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x80), res_1);
}

BOTW_EXPORT(0x021e53a0, &ForkAlwaysHoverTurn::leave_);
BOTW_EXPORT(0x021e5348, &ForkAlwaysHoverTurn::init_);
BOTW_EXPORT(0x021e539c, &ForkAlwaysHoverTurn::calc_);
BOTW_EXPORT(0x021e53fc, &ForkAlwaysHoverTurn::loadParams_);
BOTW_EXPORT(0x021e5528, &ForkAlwaysHoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
