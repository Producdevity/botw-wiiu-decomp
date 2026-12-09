// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStarAreaTag.h"

namespace uking::action {

void CollaboShootingStarAreaTag::loadParams_() {
    getMapUnitParam(&mcollaboSSFalloutFlagName_m, "collaboSSFalloutFlagName");
}

bool CollaboShootingStarAreaTag::init_(sead::Heap* heap) { return true; }

void CollaboShootingStarAreaTag::leave_() {}

bool CollaboShootingStarAreaTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e34u, 0x10486e38u, 0x1000bca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1000bc94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000bc84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000bc74u>>(type);
}

void CollaboShootingStarAreaTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void CollaboShootingStarAreaTag::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x020706f8, &CollaboShootingStarAreaTag::enter_);
BOTW_EXPORT(0x020706fc, &CollaboShootingStarAreaTag::calc_);
BOTW_EXPORT(0x02070704, &CollaboShootingStarAreaTag::loadParams_);

BOTW_EXPORT(0x020706f0, &CollaboShootingStarAreaTag::init_);
BOTW_EXPORT(0x02070700, &CollaboShootingStarAreaTag::leave_);
BOTW_EXPORT(0x02070840, &CollaboShootingStarAreaTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
