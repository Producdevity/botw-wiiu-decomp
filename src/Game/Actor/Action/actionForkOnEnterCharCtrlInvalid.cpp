// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnEnterCharCtrlInvalid.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkOnEnterCharCtrlInvalid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ce8u, 0x10488cecu, 0x100578ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100578dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100578ccu>>(type);
}

void ForkOnEnterCharCtrlInvalid::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_2 == 0) {
            mFlags.set(Flag_Changeable);
            return;
        } else {
            botw::abi::call<void>(0x03485f68u, val_2);
            mFlags.set(Flag_Changeable);
            return;
        }
    } else {
        botw::abi::call<void>(0x0344a078u, res_1);
        mFlags.set(Flag_Changeable);
        return;
    }
}

BOTW_EXPORT(0x02219530, &ForkOnEnterCharCtrlInvalid::enter_);
BOTW_EXPORT(0x02219470, &constructAction<ForkOnEnterCharCtrlInvalid, 0x10057904u>);
BOTW_EXPORT(0x022194d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02219688, &ForkOnEnterCharCtrlInvalid::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
