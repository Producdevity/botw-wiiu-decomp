// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LynelMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a04u, 0x10489a00u, 0x1007b040u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873ccu, 0x104873d0u, 0x1007b030u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x1007b020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b000u>>(type);
}

bool LynelMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c5af8u, this, heap);
}

void LynelMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020c5afcu, this, params);
    botw::abi::call<void>(0x02b3ba3cu, mMoveHelper, detail::ptrOf(mActor));
}

void LynelMove::leave_() {
    if (auto* animal_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c))
        botw::abi::call<void>(0x034679dcu, animal_unit);
    botw::abi::call<void>(0x02b3ba3cu, mMoveHelper, detail::ptrOf(mActor));
    botw::abi::call<void>(0x020c5b04u, this);
}

BOTW_EXPORT(0x022ed59c, &LynelMove::init_);
BOTW_EXPORT(0x022ed5a0, &LynelMove::enter_);
BOTW_EXPORT(0x022ed6fc, &LynelMove::leave_);
BOTW_EXPORT(0x022edbb0, &LynelMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
