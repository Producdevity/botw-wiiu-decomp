// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStarBrightTower.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ce8u, 0x10487cecu, 0x1002cde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cdd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cdc8u>>(type);
}

void CollaboShootingStarBrightTower::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03638aacu, detail::fieldPtr(this, 0x24));
    if (res_3 == 0) {
        u32 res_4 = botw::abi::call<u32>(0x02147404u, this);
        if (res_4 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 res_5 = botw::abi::call<u32>(0x036397a0u, res_3);
        if (res_5 != 0) {
            u32 res_6 = botw::abi::call<u32>(0x02147404u, this);
            if (res_6 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            detail::setFailed(this);
            u32 res_7 = botw::abi::call<u32>(0x02147404u, this);
            if (res_7 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

BOTW_EXPORT(0x021474ac, &CollaboShootingStarBrightTower::calc_);
BOTW_EXPORT(0x02147248, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021476ec, &CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
