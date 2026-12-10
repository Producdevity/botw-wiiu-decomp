// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkCapsuleWindFollow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkCapsuleWindFollow::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mDir_s, "Dir");
}

bool ForkCapsuleWindFollow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889bcu, 0x104889b8u, 0x1004f938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f918u>>(type);
}

bool ForkCapsuleWindFollow::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x0362b13cu, detail::fieldPtr(this, 0x20), heap);
    return true;
}

void ForkCapsuleWindFollow::leave_() {
    botw::abi::tail_call<void>(0x0362aee8u, detail::fieldPtr(this, 0x20), 0u);
}

BOTW_EXPORT(0x021f8564, &ForkCapsuleWindFollow::init_);
BOTW_EXPORT(0x021f888c, &ForkCapsuleWindFollow::leave_);
BOTW_EXPORT(0x021f8898, &ForkCapsuleWindFollow::loadParams_);
BOTW_EXPORT(0x021f8a50, &ForkCapsuleWindFollow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
