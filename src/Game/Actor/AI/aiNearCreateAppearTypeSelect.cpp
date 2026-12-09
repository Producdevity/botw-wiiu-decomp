// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNearCreateAppearTypeSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool NearCreateAppearTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdb8u, 0x1048cdbcu, 0x1012c2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c2ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c2bcu>>(type);
}

bool NearCreateAppearTypeSelect::init_(sead::Heap* heap) { return true; }

void NearCreateAppearTypeSelect::leave_() {}

void NearCreateAppearTypeSelect::loadParams_() {
    getMapUnitParam(&mNearCreateAppearType_m, "NearCreateAppearType");
}

BOTW_EXPORT(0x02787070, &NearCreateAppearTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02786e1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02786e70, &NearCreateAppearTypeSelect::init_);
BOTW_EXPORT(0x02786ea8, &NearCreateAppearTypeSelect::leave_);
BOTW_EXPORT(0x02786eac, &NearCreateAppearTypeSelect::loadParams_);

BOTW_EXPORT(0x02786db0, (&constructAiZero<NearCreateAppearTypeSelect, kAiCtor, 0x1012c31cu>));

} // namespace uking::ai
