// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLargeCannonRoot.h"

namespace uking::ai {

void LargeCannonRoot::loadParams_() {
    getStaticParam(&mSearchMaxDist_s, "SearchMaxDist");
    getStaticParam(&mSearchMinDist_s, "SearchMinDist");
    getStaticParam(&mSearchDistMargin_s, "SearchDistMargin");
}

bool LargeCannonRoot::init_(sead::Heap* heap) { return true; }

void LargeCannonRoot::leave_() {}

bool LargeCannonRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c888u, 0x1048c884u, 0x1011bbe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011bbd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011bbc8u>>(type);
}

BOTW_EXPORT(0x0271529c, &LargeCannonRoot::loadParams_);

BOTW_EXPORT(0x02714f3c, &LargeCannonRoot::init_);
BOTW_EXPORT(0x02715298, &LargeCannonRoot::leave_);
BOTW_EXPORT(0x02715ba8, &LargeCannonRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02715ccc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
