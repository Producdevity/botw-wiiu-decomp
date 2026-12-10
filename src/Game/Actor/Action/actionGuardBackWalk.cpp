// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardBackWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489254u, 0x10489258u, 0x100677e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x100677d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x100677c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100677b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100677a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067798u>>(type);
}

bool GuardBackWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0230b0c4u, this, heap);
}
void GuardBackWalk::calc_() { botw::abi::tail_call<void>(0x0230b260u, this); }
void GuardBackWalk::leave_() { botw::abi::tail_call<void>(0x0230b264u, this); }
void GuardBackWalk::loadParams_() { botw::abi::tail_call<void>(0x0230b268u, this); }

void GuardBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0230b0ccu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100677fcu), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0226b738, &GuardBackWalk::enter_);
BOTW_EXPORT(0x0226b734, &GuardBackWalk::init_);
BOTW_EXPORT(0x0226b788, &GuardBackWalk::calc_);
BOTW_EXPORT(0x0226b78c, &GuardBackWalk::leave_);
BOTW_EXPORT(0x0226b790, &GuardBackWalk::loadParams_);
BOTW_EXPORT(0x0226b830, &GuardBackWalk::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0226b9b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230b068u>);

BOTW_EXPORT(0x0226b6d0, &constructActionWithPad<GuardBackWalk, 0x1006780cu, 0x0230afecu, 0x78u>);

} // namespace uking::action
