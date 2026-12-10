// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnResetBasicSignalOff.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkOnResetBasicSignalOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d20u, 0x10488d24u, 0x10057ea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057e84u>>(type);
}

void ForkOnResetBasicSignalOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x030ea2f4u, this);
    if (res_1 == 0) {
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0221a2fc, &ForkOnResetBasicSignalOff::enter_);
BOTW_EXPORT(0x0221a23c, &constructAction<ForkOnResetBasicSignalOff, 0x10057ebcu>);
BOTW_EXPORT(0x0221a2a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221a430, &ForkOnResetBasicSignalOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
