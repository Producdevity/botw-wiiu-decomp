// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetItemIntoBag.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetItemIntoBag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489068u, 0x1048906cu, 0x10062728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x10062718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100626f8u>>(type);
}

void GetItemIntoBag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022532c0u, this, params);
}
void GetItemIntoBag::calc_() { botw::abi::tail_call<void>(0x0225345cu, this); }
void GetItemIntoBag::leave_() { botw::abi::tail_call<void>(0x0225346cu, this); }
void GetItemIntoBag::loadParams_() { botw::abi::tail_call<void>(0x022537fcu, this); }

BOTW_EXPORT(0x02253b1c, &GetItemIntoBag::enter_);
BOTW_EXPORT(0x02253b20, &GetItemIntoBag::calc_);
BOTW_EXPORT(0x02253b24, &GetItemIntoBag::leave_);
BOTW_EXPORT(0x02253b28, &GetItemIntoBag::loadParams_);
BOTW_EXPORT(0x02253bd0, &GetItemIntoBag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02253ccc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02253ab8, &constructActionWithPad<GetItemIntoBag, 0x10062738u, 0x02253254u, 0x0u>);

} // namespace uking::action
