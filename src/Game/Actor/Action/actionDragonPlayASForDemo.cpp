// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonPlayASForDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DragonPlayASForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x10034880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x10034870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034850u>>(type);
}

bool DragonPlayASForDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02357a88u, this, heap);
}

void DragonPlayASForDemo::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this);
    getStaticParam(&mPosition_s, "Position");
    getStaticParam(&mRotate_s, "Rotate");
}

BOTW_EXPORT(0x0216ec64, &DragonPlayASForDemo::loadParams_);
BOTW_EXPORT(0x0216e7a8, &DragonPlayASForDemo::init_);
BOTW_EXPORT(0x0216e754, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x0216efb0, &DragonPlayASForDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0216e6e4,
            &constructActionWithPad<DragonPlayASForDemo, 0x1003490cu, 0x02357934u, 0x68u>);

} // namespace uking::action
