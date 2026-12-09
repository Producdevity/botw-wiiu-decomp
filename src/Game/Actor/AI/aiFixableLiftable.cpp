// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFixableLiftable.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void FixableLiftable::loadParams_() {
    getStaticParam(&mCancelFixedScale_s, "CancelFixedScale");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

bool FixableLiftable::init_(sead::Heap* heap) { return true; }

void FixableLiftable::leave_() {}

bool FixableLiftable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf8cu, 0x1048bf90u, 0x100f6ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100f6fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6fc0u>>(type);
}

BOTW_EXPORT(0x02614fc8, &FixableLiftable::loadParams_);

BOTW_EXPORT(0x02614d6c, &FixableLiftable::init_);
BOTW_EXPORT(0x02614fc4, &FixableLiftable::leave_);
BOTW_EXPORT(0x02615200, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0261524c, &FixableLiftable::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
