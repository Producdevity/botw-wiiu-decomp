// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool Attack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048774cu, 0x10487750u, 0x1001e874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487744u, 0x10487748u, 0x1001e83cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001e82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001e81cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e80cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e7fcu>>(type);
}

void Attack::leave_() { botw::abi::tail_call<void>(0x02402228u, this); }

void Attack::loadParams_() {
    botw::abi::call<void>(0x02402278u, this);
    getStaticParam(&mASName_s, "ASName");
}

void Attack::calc_() {
    botw::abi::call<void>(0x024021d8u, this);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x114);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x020f2a8c, &Attack::calc_);
BOTW_EXPORT(0x020f2b3c, &Attack::loadParams_);
BOTW_EXPORT(0x020f2adc, &Attack::leave_);
BOTW_EXPORT(0x020f2c30, &Attack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
