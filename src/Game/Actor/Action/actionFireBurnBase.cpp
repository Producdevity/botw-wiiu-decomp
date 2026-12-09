// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFireBurnBase.h"

namespace uking::action {

void FireBurnBase::loadParams_() {
    getStaticParam(&mChemicalRigidOn_s, "ChemicalRigidOn");
    getMapUnitParam(&mInitBurnState_m, "InitBurnState");
}

bool FireBurnBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10045ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045fd4u>>(type);
}

BOTW_EXPORT(0x021d06ec, &FireBurnBase::loadParams_);

BOTW_EXPORT(0x021d04d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d0974, &FireBurnBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
