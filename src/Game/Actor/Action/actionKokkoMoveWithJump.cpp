// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMoveWithJump.h"
#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

void KokkoMoveWithJump::loadParams_() {
    botw::abi::call<void>(0x022c7020u, this); // uking::action::KokkoMove::loadParams_
    getStaticParam(&mJumpSpeed_s, "JumpSpeed");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mIsJump_d, "IsJump");
}

bool KokkoMoveWithJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489850u, 0x10489854u, 0x10075b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x10075b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075b48u>>(type);
}

bool KokkoMoveWithJump::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c5f0cu, this, heap);
}
void KokkoMoveWithJump::calc_() { botw::abi::tail_call<void>(0x022c6724u, this); }
void KokkoMoveWithJump::leave_() { botw::abi::tail_call<void>(0x022c6f54u, this); }

void KokkoMoveWithJump::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kKokkoMoveEnter = 0x022c5f14u;
    botw::abi::call<void>(kKokkoMoveEnter, this);
    auto* controller = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (controller == nullptr || detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x16c) == 0u) {
        detail::setFailed(this);
        return;
    }
    if (!detail::readBool(*mIsJump_d) || botw::abi::call<u32>(0x0344a464u, controller) != 0u) {
        return;
    }
    const auto* dir = detail::ptrOf(mJumpDir_s);
    const auto* jump_speed = detail::ptrOf(mJumpSpeed_s);
    const f32 scale = botw::abi::call<f32>(0x0344b76cu, controller);
    const f32 speed = *jump_speed * scale;
    botw::GuestLocal<sead::Vector3f> velocity(dir->x * speed, dir->y * speed, dir->z * speed);
    botw::abi::call<void>(0x0344b794u, controller, velocity.ptr());
}

BOTW_EXPORT(0x022c7764, &KokkoMoveWithJump::init_);
BOTW_EXPORT(0x022c786c, &KokkoMoveWithJump::calc_);
BOTW_EXPORT(0x022c7870, &KokkoMoveWithJump::leave_);
BOTW_EXPORT(0x022c7874, &KokkoMoveWithJump::loadParams_);

BOTW_EXPORT(0x022c7710, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c5eb8u>);
BOTW_EXPORT(0x022c7ce8, &KokkoMoveWithJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022c7768, &KokkoMoveWithJump::enter_);

} // namespace uking::action
