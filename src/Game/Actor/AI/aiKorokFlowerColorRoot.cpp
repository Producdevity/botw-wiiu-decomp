// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokFlowerColorRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void KorokFlowerColorRoot::loadParams_() {
    getMapUnitParam(&mKorokFlowerColorNum_m, "KorokFlowerColorNum");
}

bool KorokFlowerColorRoot::init_(sead::Heap* heap) { return true; }

void KorokFlowerColorRoot::leave_() {}

bool KorokFlowerColorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7e4u, 0x1048c7e8u, 0x10117dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117ddcu>>(type);
}

BOTW_EXPORT(0x026ea0dc, &KorokFlowerColorRoot::loadParams_);

BOTW_EXPORT(0x026e9e10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026e9e64, &KorokFlowerColorRoot::init_);
BOTW_EXPORT(0x026ea0d8, &KorokFlowerColorRoot::leave_);
BOTW_EXPORT(0x026ea394, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026ea3dc, &KorokFlowerColorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
