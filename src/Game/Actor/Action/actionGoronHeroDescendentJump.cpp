// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGoronHeroDescendentJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GoronHeroDescendentJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891e4u, 0x104891e8u, 0x10066398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487d74u, 0x10487d70u, 0x10066388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066368u>>(type);
}

bool GoronHeroDescendentJump::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0214e44cu, this, heap);
}
void GoronHeroDescendentJump::calc_() { botw::abi::tail_call<void>(0x0214e790u, this); }
void GoronHeroDescendentJump::leave_() { botw::abi::tail_call<void>(0x0214e980u, this); }

void GoronHeroDescendentJump::loadParams_() {
    botw::abi::call<void>(0x0214e984u, this);
    getDynamicParam(&mIsIntoCannon_d, "IsIntoCannon");
    getDynamicParam(&mJumpTargetPos_d, "JumpTargetPos");
}

void GoronHeroDescendentJump::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0214e454u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100663acu), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02266054, &GoronHeroDescendentJump::enter_);
BOTW_EXPORT(0x022660ac, &GoronHeroDescendentJump::loadParams_);
BOTW_EXPORT(0x02266050, &GoronHeroDescendentJump::init_);
BOTW_EXPORT(0x022660a4, &GoronHeroDescendentJump::calc_);
BOTW_EXPORT(0x022660a8, &GoronHeroDescendentJump::leave_);
BOTW_EXPORT(0x02265ffc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214e3f8u>);
BOTW_EXPORT(0x02266b30, &GoronHeroDescendentJump::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02265f8c,
            &constructActionWithPad<GoronHeroDescendentJump, 0x100663f0u, 0x0214e2f4u, 0x3cu>);

} // namespace uking::action
