// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieAnm.h"

namespace uking::action {

bool DieAnm::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ed0u, 0x10487ed4u, 0x10031b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10031b48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10031b38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031b18u>>(type);
}

void DieAnm::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0215fe78, &DieAnm::loadParams_);
BOTW_EXPORT(0x0215ffc0, &DieAnm::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02160100, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
