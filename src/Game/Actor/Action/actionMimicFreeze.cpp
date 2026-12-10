// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMimicFreeze.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MimicFreeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a98u, 0x10489a9cu, 0x1007c650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x1007c640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1007c620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007c610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c600u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c5f0u>>(type);
}

void MimicFreeze::loadParams_() { botw::abi::tail_call<void>(0x02232514u, this); }

void MimicFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02231d20u, this);
    u32 res_1 = botw::abi::call<u32>(0x022f6ef4u, this);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x022f6f90u, this);
}

void MimicFreeze::leave_() {
    botw::abi::call<void>(0x022321ecu, this);
    botw::abi::call<void>(0x022f7004u, this);
    botw::abi::call<void>(0x022f7090u, this);
}

BOTW_EXPORT(0x022f6fc0, &MimicFreeze::enter_);
BOTW_EXPORT(0x022f70c0, &MimicFreeze::leave_);
BOTW_EXPORT(0x022f70fc, &MimicFreeze::loadParams_);
BOTW_EXPORT(0x022f6ea0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x022f73c8, &MimicFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022f6e3c, &constructActionWithPad<MimicFreeze, 0x1007c6a4u, 0x02231908u, 0x30u>);

} // namespace uking::action
