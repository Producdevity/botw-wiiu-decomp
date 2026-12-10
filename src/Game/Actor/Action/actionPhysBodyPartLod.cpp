// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPhysBodyPartLod.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PhysBodyPartLod::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a06cu, 0x1048a070u, 0x1008d644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d624u>>(type);
}

bool PhysBodyPartLod::init_(sead::Heap* heap) { return true; }

void PhysBodyPartLod::leave_() {}

void PhysBodyPartLod::loadParams_() {
    getStaticParam(&mLodType_s, "LodType");
    getStaticParam(&mRemoveDistance_s, "RemoveDistance");
    getStaticParam(&mRemoveDistanceOffset_s, "RemoveDistanceOffset");
}

void PhysBodyPartLod::calc_() { botw::abi::tail_call<void>(0x02356590u, this); }

void PhysBodyPartLod::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x1c, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x02356590u, this);
}

BOTW_EXPORT(0x02356e00, &PhysBodyPartLod::enter_);
BOTW_EXPORT(0x02356e0c, &PhysBodyPartLod::calc_);
BOTW_EXPORT(0x02357170, &PhysBodyPartLod::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0235646c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023564c0, &PhysBodyPartLod::init_);
BOTW_EXPORT(0x02356e10, &PhysBodyPartLod::leave_);
BOTW_EXPORT(0x02356e14, &PhysBodyPartLod::loadParams_);

} // namespace uking::action
