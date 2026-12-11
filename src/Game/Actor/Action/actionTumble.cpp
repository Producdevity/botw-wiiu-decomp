// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTumble.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct TumbleActorView {
    BOTW_PAD(0x00, 0x20c);
    be<f32> mUpY{};
};
BOTW_CHECK_OFFSET(TumbleActorView, mUpY, 0x20c);

} // namespace

bool Tumble::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad34u, 0x1048ad38u, 0x100b3be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3b88u>>(type);
}

void Tumble::calc_() {
    const u32 state = static_cast<u32>(mState);
    if (state == 0u) {
        botw::abi::call<void>(0x03793fccu, &mLinearSpeed);
        botw::abi::call<void>(0x03793ad8u, &mAngularVel);
        if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
            const f32 scale = detail::readGlobal<f32>(0x100b3c34u);
            botw::abi::call<void>(0x03448b44u, phys, static_cast<f32>(mLinearSpeed) * scale);
            botw::GuestLocal<sead::Vector3f> ang;
            ang->x = static_cast<f32>(mAngularVel.x) * scale;
            ang->y = static_cast<f32>(mAngularVel.y) * scale;
            ang->z = static_cast<f32>(mAngularVel.z) * scale;
            botw::abi::call<void>(0x0344afc8u, phys, ang.ptr());
        }
        const auto* actor = reinterpret_cast<const TumbleActorView*>(detail::ptrOf(mActor));
        const f32 angle = botw::abi::call<f32>(0x04211114u, static_cast<f32>(actor->mUpY));
        if (angle >= static_cast<f32>(*detail::ptrOf(mStopThreshold_s))) {
            mState = 1u;
            botw::abi::call<void>(0x024302c4u, this);
        }
    } else if (state == 1u) {
        botw::abi::call<void>(0x0243022cu, this, detail::globalPtr(0x104c6d50u));
        botw::abi::call<void>(0x02430380u, this);
        if (static_cast<f32>(mTimer4c) > detail::readGlobal<f32>(0x100b3c38u)) {
            botw::abi::call<void>(0x037924b4u, &mTimer4c);
        } else {
            detail::setFinished(this);
        }
    }
}

void Tumble::leave_() { botw::abi::tail_call<void>(0x0294f828u, detail::ptrOf(mActor), mSub58); }

BOTW_EXPORT(0x024304c0, &Tumble::calc_);
BOTW_EXPORT(0x02430664, &Tumble::leave_);
BOTW_EXPORT(0x0243085c, &Tumble::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
