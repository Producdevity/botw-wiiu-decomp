// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPredictVacuumShoot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PredictVacuumShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895e0u, 0x104895e4u, 0x1008f69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f68cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f67cu>>(type);
}

bool PredictVacuumShoot::init_(sead::Heap* heap) {
    (void)heap;
    return botw::abi::tail_call<bool>(0x02b7e15cu, detail::fieldPtr(this, 0x4c));
}

BOTW_EXPORT(0x02361c70, &PredictVacuumShoot::init_);
BOTW_EXPORT(0x02362278, &PredictVacuumShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
