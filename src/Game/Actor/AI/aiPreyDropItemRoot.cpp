// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyDropItemRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool PreyDropItemRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x027fb15cu, this, heap))
        return false;
    mField164 = 1u;
    return true;
}

void PreyDropItemRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mMaxDropCount_s, "MaxDropCount");
    getStaticParam(&mForceDeleteInterval_s, "ForceDeleteInterval");
    getStaticParam(&mInitialVelocity_s, "InitialVelocity");
}

bool PreyDropItemRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0b8u, 0x1048d0bcu, 0x101387d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x101387c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101387b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101387a8u>>(type);
}

BOTW_EXPORT(0x027eeca8, &PreyDropItemRoot::init_);
BOTW_EXPORT(0x027eef90, &PreyDropItemRoot::loadParams_);

BOTW_EXPORT(0x027eec54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fb01cu>);
BOTW_EXPORT(0x027ef1ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ef1f8, &PreyDropItemRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
