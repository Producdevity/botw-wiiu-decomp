// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSearch.h"

namespace uking::action {

bool Search::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a40cu, 0x1048a410u, 0x10098818u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10098808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100987f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100987e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100987d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100987c8u>>(type);
}

void Search::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mNoChangeTime_s, "NoChangeTime");
}

BOTW_EXPORT(0x0239960c, &Search::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0239978c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239948c, &Search::loadParams_);

} // namespace uking::action
