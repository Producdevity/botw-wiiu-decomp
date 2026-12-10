// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetRupee.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetRupee::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489078u, 0x1048907cu, 0x100628c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x100628b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100628a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062894u>>(type);
}

bool GetRupee::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022532b8u, this, heap);
}
void GetRupee::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022532c0u, this, params);
}
void GetRupee::calc_() { botw::abi::tail_call<void>(0x0225345cu, this); }
void GetRupee::leave_() { botw::abi::tail_call<void>(0x0225346cu, this); }
void GetRupee::loadParams_() { botw::abi::tail_call<void>(0x022537fcu, this); }

BOTW_EXPORT(0x02253f98, &GetRupee::init_);
BOTW_EXPORT(0x02253f9c, &GetRupee::enter_);
BOTW_EXPORT(0x02253fa0, &GetRupee::calc_);
BOTW_EXPORT(0x02253fa4, &GetRupee::leave_);
BOTW_EXPORT(0x02253fa8, &GetRupee::loadParams_);
BOTW_EXPORT(0x02254050, &GetRupee::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0225414c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02253f34, &constructActionWithPad<GetRupee, 0x100628d4u, 0x02253254u, 0x0u>);

} // namespace uking::action
