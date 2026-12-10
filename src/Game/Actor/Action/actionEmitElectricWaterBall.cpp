// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEmitElectricWaterBall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EmitElectricWaterBall::loadParams_() { getStaticParam(&mActorName_s, "ActorName"); }

bool EmitElectricWaterBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488148u, 0x1048814cu, 0x100386a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038670u>>(type);
}

bool EmitElectricWaterBall::init_(sead::Heap* heap) {
    (void)heap;
    u32 res_1 = botw::abi::call<u32>(0x021827c8u, this);
    if (res_1 != 0) {
        return true;
    }
    u32 res_2 = botw::abi::call<u32>(0x0294ba8cu, res_1);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void EmitElectricWaterBall::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02182aacu, this);
    detail::setFinished(this);
}

BOTW_EXPORT(0x02182a60, &EmitElectricWaterBall::init_);
BOTW_EXPORT(0x02182c00, &EmitElectricWaterBall::enter_);
BOTW_EXPORT(0x02182c3c, &EmitElectricWaterBall::loadParams_);
BOTW_EXPORT(0x02182d70, &EmitElectricWaterBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
