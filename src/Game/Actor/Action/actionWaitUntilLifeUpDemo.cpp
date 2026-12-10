// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitUntilLifeUpDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitUntilLifeUpDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae5cu, 0x1048ae60u, 0x100b8288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8268u>>(type);
}

void WaitUntilLifeUpDemo::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03072538u, res_2);
    if (res_3 != 0) {
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x03072870u, res_3);
    if (res_4 != 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0244b0bc, &WaitUntilLifeUpDemo::calc_);
BOTW_EXPORT(0x0244aff8, &constructAction<WaitUntilLifeUpDemo, 0x100b82acu>);
BOTW_EXPORT(0x0244b05c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244b400, &WaitUntilLifeUpDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
