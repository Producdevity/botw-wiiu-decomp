// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPowerupRune.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PowerupRune::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0f4u, 0x1048a0f8u, 0x1008f370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f350u>>(type);
}

bool PowerupRune::init_(sead::Heap* heap) { return true; }

void PowerupRune::loadParams_() { getDynamicParam(&mRuneType_d, "RuneType"); }

bool PowerupRune::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mRuneType_d), 0x0);
    if (val_1 != 2u) {
        return true;
    }
    botw::abi::call<void>(0x03395fa4u, 1u);
    return true;
}

BOTW_EXPORT(0x02360b00, &PowerupRune::oneShot_);
BOTW_EXPORT(0x02360f60, &PowerupRune::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02360aac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02360b38, &PowerupRune::init_);
BOTW_EXPORT(0x02360b40, &PowerupRune::loadParams_);

BOTW_EXPORT(0x02360a40, &constructAction<PowerupRune, 0x1008f394u>);

} // namespace uking::action
