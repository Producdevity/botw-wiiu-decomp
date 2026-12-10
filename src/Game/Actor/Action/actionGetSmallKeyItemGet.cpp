// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetSmallKeyItemGet.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetSmallKeyItemGet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489080u, 0x10489084u, 0x10062a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x100629fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100629ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100629dcu>>(type);
}

void GetSmallKeyItemGet::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022532c0u, this, params);
}
void GetSmallKeyItemGet::calc_() { botw::abi::tail_call<void>(0x0225345cu, this); }
void GetSmallKeyItemGet::leave_() { botw::abi::tail_call<void>(0x0225346cu, this); }
void GetSmallKeyItemGet::loadParams_() { botw::abi::tail_call<void>(0x022537fcu, this); }

BOTW_EXPORT(0x02254204, &GetSmallKeyItemGet::enter_);
BOTW_EXPORT(0x02254208, &GetSmallKeyItemGet::calc_);
BOTW_EXPORT(0x0225420c, &GetSmallKeyItemGet::leave_);
BOTW_EXPORT(0x02254210, &GetSmallKeyItemGet::loadParams_);
BOTW_EXPORT(0x022542b4, &GetSmallKeyItemGet::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022543b0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x022541a0,
            &constructActionWithPad<GetSmallKeyItemGet, 0x10062a1cu, 0x02253254u, 0x0u>);

} // namespace uking::action
