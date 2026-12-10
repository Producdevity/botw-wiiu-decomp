// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerInAreaAutoEnemyForbidTag.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerInAreaAutoEnemyForbidTag::loadParams_() {
    botw::abi::call<void>(0x021073a8u, this); // base::loadParams_
    getMapUnitParam(&mNonAutoPlacementAnimal_m, "NonAutoPlacementAnimal");
    getMapUnitParam(&mNonAutoPlacementBird_m, "NonAutoPlacementBird");
    getMapUnitParam(&mNonAutoPlacementEnemy_m, "NonAutoPlacementEnemy");
    getMapUnitParam(&mNonAutoPlacementFish_m, "NonAutoPlacementFish");
    getMapUnitParam(&mNonAutoPlacementInsect_m, "NonAutoPlacementInsect");
    getMapUnitParam(&mNonAutoPlacementMaterial_m, "NonAutoPlacementMaterial");
    getMapUnitParam(&mNonEnemySearchPlayer_m, "NonEnemySearchPlayer");
}

bool PlayerInAreaAutoEnemyForbidTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0bcu, 0x1048a0c0u, 0x1008e9f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487894u, 0x10487898u, 0x1008e9e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e9d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e9c0u>>(type);
}

void PlayerInAreaAutoEnemyForbidTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02107334u, this, params);
}
void PlayerInAreaAutoEnemyForbidTag::calc_() { botw::abi::tail_call<void>(0x02107338u, this); }

bool PlayerInAreaAutoEnemyForbidTag::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0210732cu, this, heap);
    if (res_1 != 0) {
        detail::writeField<u8>(this, 0x2c, static_cast<u8>(0u));
        return true;
    }
    return false;
}

void PlayerInAreaAutoEnemyForbidTag::leave_() {
    botw::abi::call<void>(0x021073a4u, this);
    detail::vcallAt<void>(this, 0xc, 0x10c);
}

BOTW_EXPORT(0x0235daec, &PlayerInAreaAutoEnemyForbidTag::init_);
BOTW_EXPORT(0x0235db4c, &PlayerInAreaAutoEnemyForbidTag::leave_);
BOTW_EXPORT(0x0235db44, &PlayerInAreaAutoEnemyForbidTag::enter_);
BOTW_EXPORT(0x0235db48, &PlayerInAreaAutoEnemyForbidTag::calc_);
BOTW_EXPORT(0x0235db8c, &PlayerInAreaAutoEnemyForbidTag::loadParams_);

BOTW_EXPORT(0x0235da98, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021072d8u>);
BOTW_EXPORT(0x0235e004, &PlayerInAreaAutoEnemyForbidTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
