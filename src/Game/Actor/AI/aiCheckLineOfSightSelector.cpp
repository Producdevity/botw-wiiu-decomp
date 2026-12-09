// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCheckLineOfSightSelector.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void CheckLineOfSightSelector::loadParams_() {
    getStaticParam(&mDirectionNum_s, "DirectionNum");
    getStaticParam(&mDirectionAngle_s, "DirectionAngle");
    getStaticParam(&mDistance_s, "Distance");
    getStaticParam(&mRadiusScale_s, "RadiusScale");
}

bool CheckLineOfSightSelector::init_(sead::Heap* heap) { return true; }

void CheckLineOfSightSelector::leave_() {}

bool CheckLineOfSightSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b780u, 0x1048b784u, 0x100d9108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d90f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d90e8u>>(type);
}

BOTW_EXPORT(0x0253b714, &CheckLineOfSightSelector::loadParams_);

BOTW_EXPORT(0x0253b0c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0253b118, &CheckLineOfSightSelector::init_);
BOTW_EXPORT(0x0253b710, &CheckLineOfSightSelector::leave_);
BOTW_EXPORT(0x0253b898, &CheckLineOfSightSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0253b034, (&constructAiZero<CheckLineOfSightSelector, kAiCtor, 0x100d91a0u>));

} // namespace uking::ai
