// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearFullPouchInfo.h"

namespace uking::action {

void AppearFullPouchInfo::loadParams_() { getDynamicParam(&mPorchItemName_d, "PorchItemName"); }

bool AppearFullPouchInfo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875c8u, 0x104875ccu, 0x1001a5f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a5d4u>>(type);
}

bool AppearFullPouchInfo::oneShot_() {
    botw::abi::call<void>(0x03073348u, &mPorchItemName_d);
    return true;
}

BOTW_EXPORT(0x020d4f64, &AppearFullPouchInfo::oneShot_);
BOTW_EXPORT(0x020d4f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d4f94, &AppearFullPouchInfo::loadParams_);
BOTW_EXPORT(0x020d556c, &AppearFullPouchInfo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
