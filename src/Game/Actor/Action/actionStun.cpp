// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStun.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Stun::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
}

bool Stun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9dcu, 0x1048a9d8u, 0x100aac98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aac88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aac78u>>(type);
}

void Stun::calc_() {
    const u32 state = static_cast<u32>(mState);
    const f32 damp = detail::readGlobal<f32>(0x100aacc8u);
    if (state == 0u) {
        if (botw::abi::call<u32>(0x024036ccu, this) == 0u) {
            botw::abi::call<void>(0x037940ecu, &mLinearSpeed, damp);
            botw::abi::call<void>(0x03793c14u, &mAngularVel, damp);
        }
        botw::abi::call<void>(0x037924b4u, &mTimer);
        if (static_cast<f32>(mTimer) <= detail::readGlobal<f32>(0x100aacccu)) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100aacd8u), 0u, 0u, 0u,
                                  detail::readGlobal<f32>(0x100aacb4u));
            mState = 1u;
        }
    } else if (state == 1u) {
        botw::abi::call<void>(0x03793c14u, &mAngularVel, damp);
        botw::abi::call<void>(0x037940ecu, &mLinearSpeed, detail::readGlobal<f32>(0x100aacd0u));
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::setFinished(this);
        }
    } else {
        detail::setFailed(this);
    }

    botw::abi::call<void>(0x03793ad8u, &mAngularVel);
    botw::abi::call<void>(0x03793fccu, &mLinearSpeed);
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        const f32 scale = detail::readGlobal<f32>(0x100aacd4u);
        botw::abi::call<void>(0x03448b44u, phys, static_cast<f32>(mLinearSpeed) * scale);
        botw::GuestLocal<sead::Vector3f> ang;
        ang->x = static_cast<f32>(mAngularVel.x) * scale;
        ang->y = static_cast<f32>(mAngularVel.y) * scale;
        ang->z = static_cast<f32>(mAngularVel.z) * scale;
        botw::abi::call<void>(0x0344afc8u, phys, ang.ptr());
    }
}

BOTW_EXPORT(0x02403a10, &Stun::calc_);
BOTW_EXPORT(0x02403bc8, &Stun::loadParams_);
BOTW_EXPORT(0x02403d78, &Stun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02403e38, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
