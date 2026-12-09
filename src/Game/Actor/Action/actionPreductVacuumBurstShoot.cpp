// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPreductVacuumBurstShoot.h"

namespace uking::action {

void PreductVacuumBurstShoot::loadParams_() {
    botw::abi::call<void>(0x022a0ad8u, this); // base::loadParams_
    getStaticParam(&mBulletOffset_s, "BulletOffset");
    getStaticParam(&mPartsKey2_s, "PartsKey2");
    getStaticParam(&mPartsKey3_s, "PartsKey3");
}

bool PreductVacuumBurstShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a110u, 0x1048a10cu, 0x1008f85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104895e8u, 0x104895ecu, 0x1008f84cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104895e0u, 0x104895e4u, 0x1008f83cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f81cu>>(type);
}

bool PreductVacuumBurstShoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a0a1cu, this, heap);
}
void PreductVacuumBurstShoot::calc_() { botw::abi::tail_call<void>(0x022a0a90u, this); }
void PreductVacuumBurstShoot::leave_() { botw::abi::tail_call<void>(0x022a0a94u, this); }

BOTW_EXPORT(0x02362464, &PreductVacuumBurstShoot::init_);
BOTW_EXPORT(0x0236250c, &PreductVacuumBurstShoot::calc_);
BOTW_EXPORT(0x02362510, &PreductVacuumBurstShoot::leave_);
BOTW_EXPORT(0x02362514, &PreductVacuumBurstShoot::loadParams_);

BOTW_EXPORT(0x02362410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a09bcu>);
BOTW_EXPORT(0x02362854, &PreductVacuumBurstShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
