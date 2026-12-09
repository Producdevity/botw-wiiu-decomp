// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordChemicalPlus.h"

namespace uking::action {

bool SiteBossSwordChemicalPlus::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7d8u, 0x1048a7dcu, 0x100a4d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a4d14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a4d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4ce4u>>(type);
}

void SiteBossSwordChemicalPlus::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }
void SiteBossSwordChemicalPlus::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

BOTW_EXPORT(0x023dc7e8, &SiteBossSwordChemicalPlus::leave_);
BOTW_EXPORT(0x023dc7ec, &SiteBossSwordChemicalPlus::loadParams_);
BOTW_EXPORT(0x023dc48c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023dcab8, &SiteBossSwordChemicalPlus::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
