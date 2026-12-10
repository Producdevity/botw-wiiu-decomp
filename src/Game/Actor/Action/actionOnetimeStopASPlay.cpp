// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeStopASPlay.h"

namespace uking::action {

bool OnetimeStopASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008a964u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008a954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008a944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008a934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a924u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a914u>>(type);
}

void OnetimeStopASPlay::calc_() { botw::abi::tail_call<void>(0x0234565cu, this); }
void OnetimeStopASPlay::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void OnetimeStopASPlay::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02344994, &OnetimeStopASPlay::loadParams_);
BOTW_EXPORT(0x0234498c, &OnetimeStopASPlay::calc_);
BOTW_EXPORT(0x02344990, &OnetimeStopASPlay::leave_);
BOTW_EXPORT(0x02344afc, &OnetimeStopASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02344c7c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
