// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStartFlying.h"

namespace uking::action {

bool CollaboShootingStartFlying::init_(sead::Heap* heap) { return true; }

void CollaboShootingStartFlying::leave_() {}

bool CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cf4u, 0x10487cf0u, 0x1002cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cf34u>>(type);
}

BOTW_EXPORT(0x021478b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02147904, &CollaboShootingStartFlying::init_);
BOTW_EXPORT(0x021485f4, &CollaboShootingStartFlying::leave_);
BOTW_EXPORT(0x021487f8, &CollaboShootingStartFlying::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
