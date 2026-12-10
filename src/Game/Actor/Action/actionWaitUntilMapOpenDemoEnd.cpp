// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitUntilMapOpenDemoEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitUntilMapOpenDemoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae64u, 0x1048ae68u, 0x100b83ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b83bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b83acu>>(type);
}

void WaitUntilMapOpenDemoEnd::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03077b84u, res_2);
    if (res_3 == 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0244b580, &WaitUntilMapOpenDemoEnd::calc_);
BOTW_EXPORT(0x0244b4bc, &constructAction<WaitUntilMapOpenDemoEnd, 0x100b83f0u>);
BOTW_EXPORT(0x0244b520, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244b8b8, &WaitUntilMapOpenDemoEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
