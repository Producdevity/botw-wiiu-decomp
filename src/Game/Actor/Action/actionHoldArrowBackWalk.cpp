// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoldArrowBackWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HoldArrowBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893f0u, 0x104893f4u, 0x1006b1d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x1006b1c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x1006b1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b1a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b184u>>(type);
}

void HoldArrowBackWalk::loadParams_() {
    botw::abi::call<void>(0x0230b268u, this);
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

BOTW_EXPORT(0x0227c494, &HoldArrowBackWalk::loadParams_);
BOTW_EXPORT(0x0227c5d8, &HoldArrowBackWalk::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227c758, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230b068u>);

BOTW_EXPORT(0x0227c1b4,
            &constructActionWithPad<HoldArrowBackWalk, 0x1006b214u, 0x0230afecu, 0x78u>);

} // namespace uking::action
