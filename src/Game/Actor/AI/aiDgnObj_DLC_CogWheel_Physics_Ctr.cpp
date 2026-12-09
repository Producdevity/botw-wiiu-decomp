// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel_Physics_Ctr.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DgnObj_DLC_CogWheel_Physics_Ctr::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a8u, 0x1048b9acu, 0x100dfcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfcc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfcb0u>>(type);
}

bool DgnObj_DLC_CogWheel_Physics_Ctr::init_(sead::Heap* heap) { return true; }

void DgnObj_DLC_CogWheel_Physics_Ctr::leave_() {}

void DgnObj_DLC_CogWheel_Physics_Ctr::loadParams_() { getStaticParam(&mStateRot_s, "StateRot"); }

BOTW_EXPORT(0x02560f44, &DgnObj_DLC_CogWheel_Physics_Ctr::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02560ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02560b28, &DgnObj_DLC_CogWheel_Physics_Ctr::init_);
BOTW_EXPORT(0x02560d3c, &DgnObj_DLC_CogWheel_Physics_Ctr::leave_);
BOTW_EXPORT(0x02560d40, &DgnObj_DLC_CogWheel_Physics_Ctr::loadParams_);

BOTW_EXPORT(0x02560a68, (&constructAiZero<DgnObj_DLC_CogWheel_Physics_Ctr, kAiCtor, 0x100dfd04u>));

} // namespace uking::ai
