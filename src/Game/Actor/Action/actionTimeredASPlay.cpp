// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredASPlay.h"

namespace uking::action {

bool TimeredASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x100b2618u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x100b2608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b25f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b25e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b25d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b25c8u>>(type);
}

void TimeredASPlay::loadParams_() {
    botw::abi::call<void>(0x024468d0u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0242a698, &TimeredASPlay::loadParams_);
BOTW_EXPORT(0x0242a78c, &TimeredASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242a90c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
