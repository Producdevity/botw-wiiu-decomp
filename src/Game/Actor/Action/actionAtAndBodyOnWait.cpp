// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAtAndBodyOnWait.h"

namespace uking::action {

bool AtAndBodyOnWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d88u, 0x10486d8cu, 0x1000b1a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d80u, 0x10486d84u, 0x1000b198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b178u>>(type);
}

bool AtAndBodyOnWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020f2030u, this, heap);
}

void AtAndBodyOnWait::loadParams_() {
    botw::abi::call<void>(0x020f2374u, this); // base::loadParams_
    getStaticParam(&mBodyName_s, "BodyName");
}

void AtAndBodyOnWait::calc_() { botw::abi::tail_call<void>(0x020f21f4u, this); }

BOTW_EXPORT(0x0206b9f0, &AtAndBodyOnWait::calc_);
BOTW_EXPORT(0x0206bb80, &AtAndBodyOnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0206b7cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0206b820, &AtAndBodyOnWait::init_);
BOTW_EXPORT(0x0206ba38, &AtAndBodyOnWait::loadParams_);

} // namespace uking::action
