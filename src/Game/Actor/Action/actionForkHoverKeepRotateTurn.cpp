// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHoverKeepRotateTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkHoverKeepRotateTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ba0u, 0x10488ba4u, 0x10054a5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b98u, 0x10488b9cu, 0x10054a4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054a3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054a2cu>>(type);
}

bool ForkHoverKeepRotateTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02210184u, this, heap);
}
void ForkHoverKeepRotateTurn::calc_() { botw::abi::tail_call<void>(0x022101e8u, this); }
void ForkHoverKeepRotateTurn::loadParams_() { botw::abi::tail_call<void>(0x022105d0u, this); }

void ForkHoverKeepRotateTurn::leave_() {
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_1);
    botw::abi::call<void>(0x02210af8u, this);
}

BOTW_EXPORT(0x0220e56c, &ForkHoverKeepRotateTurn::leave_);
BOTW_EXPORT(0x0220e518, &ForkHoverKeepRotateTurn::init_);
BOTW_EXPORT(0x0220e568, &ForkHoverKeepRotateTurn::calc_);
BOTW_EXPORT(0x0220e5c8, &ForkHoverKeepRotateTurn::loadParams_);
BOTW_EXPORT(0x0220e6ac, &ForkHoverKeepRotateTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
