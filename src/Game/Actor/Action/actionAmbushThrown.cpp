// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAmbushThrown.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AmbushThrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048737cu, 0x10487380u, 0x10016908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487374u, 0x10487378u, 0x100168f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100168e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100168d8u>>(type);
}

bool AmbushThrown::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023701a4u, this, heap);
}
void AmbushThrown::calc_() { botw::abi::tail_call<void>(0x02370420u, this); }
void AmbushThrown::leave_() { botw::abi::tail_call<void>(0x02370478u, this); }
void AmbushThrown::loadParams_() { botw::abi::tail_call<void>(0x023704b8u, this); }

void AmbushThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023701acu, this);
    botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x020bf6f0, &AmbushThrown::enter_);
BOTW_EXPORT(0x020bf6ec, &AmbushThrown::init_);
BOTW_EXPORT(0x020bf730, &AmbushThrown::calc_);
BOTW_EXPORT(0x020bf734, &AmbushThrown::leave_);
BOTW_EXPORT(0x020bf738, &AmbushThrown::loadParams_);
BOTW_EXPORT(0x020bf698, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236fffcu>);
BOTW_EXPORT(0x020bf810, &AmbushThrown::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bf634, &constructActionWithPad<AmbushThrown, 0x10016920u, 0x0236ff5cu, 0x18u>);

} // namespace uking::action
