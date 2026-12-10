// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventFireControl.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventFireControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883a4u, 0x104883a8u, 0x1003e6d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e6c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e6b0u>>(type);
}

bool EventFireControl::init_(sead::Heap* heap) { return true; }

void EventFireControl::loadParams_() { getDynamicParam(&mReleaseFire_d, "ReleaseFire"); }

bool EventFireControl::oneShot_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return true;
    } else {
        u8 val_2 = detail::readField<u8>(detail::ptrOf(mReleaseFire_d), 0x0);
        if (val_2 == 0) {
            botw::abi::call<void>(0x031979fcu, res_1, 0u, 2u, 0u, 1u, 0u);
            return true;
        } else {
            botw::abi::call<void>(0x031968e4u, res_1);
            return true;
        }
    }
}

BOTW_EXPORT(0x021a6d98, &EventFireControl::oneShot_);
BOTW_EXPORT(0x021a723c, &EventFireControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a6d44, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021a6e14, &EventFireControl::init_);
BOTW_EXPORT(0x021a6e1c, &EventFireControl::loadParams_);

BOTW_EXPORT(0x021a6cd8, &constructAction<EventFireControl, 0x1003e6f4u>);

} // namespace uking::action
