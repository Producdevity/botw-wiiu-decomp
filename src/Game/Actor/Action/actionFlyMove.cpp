// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886e4u, 0x104886e8u, 0x100489e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100489d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100489c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100489b8u>>(type);
}

bool FlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021da624u, this, heap);
}
void FlyMove::calc_() { botw::abi::tail_call<void>(0x021db02cu, this); }
void FlyMove::leave_() { botw::abi::tail_call<void>(0x021db090u, this); }

void FlyMove::loadParams_() {
    botw::abi::call<void>(0x021db0e8u, this);
    getStaticParam(&mASName_s, "ASName");
}

void FlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021da62cu, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x8c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x021da29c, &FlyMove::enter_);
BOTW_EXPORT(0x021da304, &FlyMove::loadParams_);
BOTW_EXPORT(0x021da298, &FlyMove::init_);
BOTW_EXPORT(0x021da2fc, &FlyMove::calc_);
BOTW_EXPORT(0x021da300, &FlyMove::leave_);
BOTW_EXPORT(0x021da3f8, &FlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
