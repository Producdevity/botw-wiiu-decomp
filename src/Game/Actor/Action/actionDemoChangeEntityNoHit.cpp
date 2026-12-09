// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoChangeEntityNoHit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void DemoChangeEntityNoHit::loadParams_() {
    getStaticParam(&mSetMotionType_s, "SetMotionType");
    getStaticParam(&mIsNoHit_s, "IsNoHit");
}

bool DemoChangeEntityNoHit::init_(sead::Heap* heap) { return true; }

bool DemoChangeEntityNoHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e00u, 0x10487e04u, 0x1002f9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f9b8u>>(type);
}

BOTW_EXPORT(0x02154e94, &DemoChangeEntityNoHit::loadParams_);

BOTW_EXPORT(0x02154cbc, &constructAction<DemoChangeEntityNoHit, 0x1002fa08u>);
BOTW_EXPORT(0x02154d2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02154e8c, &DemoChangeEntityNoHit::init_);
BOTW_EXPORT(0x02154fec, &DemoChangeEntityNoHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
