// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantRoamSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool GiantRoamSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c210u, 0x1048c214u, 0x10101370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101350u>>(type);
}

bool GiantRoamSelect::init_(sead::Heap* heap) { return true; }

void GiantRoamSelect::leave_() {}

void GiantRoamSelect::loadParams_() { getMapUnitParam(&mGiantRoamType_m, "GiantRoamType"); }

BOTW_EXPORT(0x02657038, &GiantRoamSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02656e14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02656e68, &GiantRoamSelect::init_);
BOTW_EXPORT(0x02656f38, &GiantRoamSelect::leave_);
BOTW_EXPORT(0x02656f3c, &GiantRoamSelect::loadParams_);

BOTW_EXPORT(0x02656da8, (&constructAiZero<GiantRoamSelect, kAiCtor, 0x101013b8u>));

} // namespace uking::ai
