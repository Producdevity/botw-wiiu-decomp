// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForStaminaUpDemoEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitForStaminaUpDemoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae24u, 0x1048ae28u, 0x100b7aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7a8cu>>(type);
}

void WaitForStaminaUpDemoEnd::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x02b7865cu, res_2);
    if (res_3 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02449d4c, &WaitForStaminaUpDemoEnd::calc_);
BOTW_EXPORT(0x02449c88, &constructAction<WaitForStaminaUpDemoEnd, 0x100b7ac4u>);
BOTW_EXPORT(0x02449cec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02449eb8, &WaitForStaminaUpDemoEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
