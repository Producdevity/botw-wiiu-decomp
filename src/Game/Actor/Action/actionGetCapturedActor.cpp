// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetCapturedActor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetCapturedActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489050u, 0x10489054u, 0x100621ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x100621bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100621acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006219cu>>(type);
}

bool GetCapturedActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022532b8u, this, heap);
}
void GetCapturedActor::calc_() { botw::abi::tail_call<void>(0x0225345cu, this); }
void GetCapturedActor::leave_() { botw::abi::tail_call<void>(0x0225346cu, this); }
void GetCapturedActor::loadParams_() { botw::abi::tail_call<void>(0x022537fcu, this); }

BOTW_EXPORT(0x02252768, &GetCapturedActor::init_);
BOTW_EXPORT(0x02252800, &GetCapturedActor::calc_);
BOTW_EXPORT(0x02252804, &GetCapturedActor::leave_);
BOTW_EXPORT(0x02252808, &GetCapturedActor::loadParams_);
BOTW_EXPORT(0x02252714, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022528f8, &GetCapturedActor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022526b0, &constructActionWithPad<GetCapturedActor, 0x100621f4u, 0x02253254u, 0x0u>);

} // namespace uking::action
