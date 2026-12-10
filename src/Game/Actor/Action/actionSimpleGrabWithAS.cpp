// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleGrabWithAS.h"

namespace uking::action {

bool SimpleGrabWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a69cu, 0x1048a6a0u, 0x1009f728u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a68cu, 0x1048a690u, 0x1009f718u>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x1009f708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1009f6f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009f6e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009f6d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f6c8u>>(type);
}

void SimpleGrabWithAS::loadParams_() {
    botw::abi::call<void>(0x023b9244u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023b970c, &SimpleGrabWithAS::loadParams_);
BOTW_EXPORT(0x023b96b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023b91f0u>);
BOTW_EXPORT(0x023b989c, &SimpleGrabWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
