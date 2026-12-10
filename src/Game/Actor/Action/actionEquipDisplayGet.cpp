// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplayGet.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EquipDisplayGet::loadParams_() {
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

bool EquipDisplayGet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488204u, 0x10488208u, 0x1003a5ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a5dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a5ccu>>(type);
}

void EquipDisplayGet::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0218d8b0u, this);
    detail::setFinished(this);
}

BOTW_EXPORT(0x0218da64, &EquipDisplayGet::enter_);
BOTW_EXPORT(0x0218d7e4, &constructAction<EquipDisplayGet, 0x1003a654u>);
BOTW_EXPORT(0x0218d854, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0218daa0, &EquipDisplayGet::loadParams_);
BOTW_EXPORT(0x0218ddc8, &EquipDisplayGet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
