// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatWaitEx.h"

#include <algorithm>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionVector.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

constexpr u32 kGetCharacterController = 0x037966a8u;
constexpr u32 kGetAngularVelocity = 0x0344e698u;

/// Character controller, as far as it is used here.
struct WaterFloatController {
    static constexpr u32 kStateFlag_Sinking = 0x10;

    bool isSinking() const { return mWaterState == 1 || (mStateFlags & kStateFlag_Sinking) != 0; }

    BOTW_PAD(0x00, 0xe6);
    be<u16> mStateFlags;
    BOTW_PAD(0xe8, 0x64);
    sead::Vector3f mWaterFlow;
    u8 mWaterState;
};
BOTW_CHECK_OFFSET(WaterFloatController, mStateFlags, 0xe6);
BOTW_CHECK_OFFSET(WaterFloatController, mWaterFlow, 0x14c);
BOTW_CHECK_OFFSET(WaterFloatController, mWaterState, 0x158);

void scale(sead::Vector3f& vector, f32 factor) {
    vector.x = vector.x * factor;
    vector.y = vector.y * factor;
    vector.z = vector.z * factor;
}

sead::Vector3f add(const sead::Vector3f& a, const sead::Vector3f& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

f32 dot(const sead::Vector3f& a, const sead::Vector3f& b) {
    return std::fmaf(a.z, b.z, a.x * b.x + a.y * b.y);
}

/// Normalizes a vector that has no height, and returns its former length.
f32 normalizeHorizontal(sead::Vector3f& vector) {
    const f32 x = vector.x;
    const f32 z = vector.z;
    const f32 squared_length = std::fmaf(x, x, z * z);
    if (!(squared_length > 0.0f))
        return squared_length;
    const f32 inverse_length = detail::invSqrt(squared_length);
    scale(vector, inverse_length);
    return squared_length * inverse_length;
}

void setLength(sead::Vector3f& vector, f32 length) {
    const f32 x = vector.x;
    const f32 y = vector.y;
    const f32 z = vector.z;
    const f32 squared_length = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (squared_length > 0.0f)
        scale(vector, detail::scaledInvSqrt(squared_length, length));
}

sead::Vector3f getFront(const actor::ActorView& owner) {
    return {owner.mMtx[0][2], owner.mMtx[1][2], owner.mMtx[2][2]};
}

} // namespace

bool WaterFloatWaitEx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af9cu, 0x1048af98u, 0x100bbb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048af90u, 0x1048af94u, 0x100bbb8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bbb7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bbb6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bbb5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bbb4cu>>(type);
}

bool WaterFloatWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f5e4u, this, heap);
}

void WaterFloatWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetMotion = 0x0344e73cu;
    constexpr u32 kGetMotionVelocity = 0x034aaad0u;
    constexpr f32 kMaxVelocityRate = 30.0f;
    constexpr f32 kDirectionRate = 0.6f;

    WaterFloatWait::enter_(params);
    auto* controller =
        botw::abi::call<WaterFloatController*>(kGetCharacterController, detail::ptrOf(mActor));
    if (controller == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::Vector3f> velocity{};
    botw::abi::call<void>(kGetMotionVelocity, botw::abi::call<void*>(kGetMotion, controller),
                          velocity.ptr());
    const f32 max_speed =
        static_cast<f32>(*detail::ptrOf(mAdditionalVelocityMax_s)) * kMaxVelocityRate;
    const sead::Vector3f front = getFront(*actor::actorView(mActor));

    mAdditionalVelocity = *velocity;
    mAdditionalVelocity.y = 0.0f;
    const f32 speed = normalizeHorizontal(mAdditionalVelocity);
    // Slower the more the actor moves backwards.
    const f32 alignment = dot(front, mAdditionalVelocity);
    const f32 rate = detail::clampUnit((alignment + 1.0f) * kDirectionRate);
    setLength(mAdditionalVelocity, std::min(speed, max_speed) * rate);

    botw::GuestLocal<sead::Vector3f> angular_velocity{};
    botw::abi::call<void>(kGetAngularVelocity, controller, angular_velocity.ptr());
    mAdditionalAngularVelocity = *angular_velocity;
}

void WaterFloatWaitEx::calc_() {
    constexpr u32 kPow = 0x0421067cu;
    constexpr u32 kGetVelocity = 0x0344a890u;
    constexpr u32 kSetVelocity = 0x0344ae90u;
    constexpr u32 kSetAngularVelocity = 0x0344afc8u;
    constexpr u32 kIsAffectedByWater = 0x0245ff0cu;
    constexpr u32 kGetMass = 0x0344b76cu;
    constexpr u32 kApplyImpulse = 0x0344b794u;
    constexpr f32 kSinkVelocity = -0.1f;

    WaterFloatWait::calc_();
    auto* controller =
        botw::abi::call<WaterFloatController*>(kGetCharacterController, detail::ptrOf(mActor));
    if (controller == nullptr) {
        setFailed();
        return;
    }

    const f32 delta_time = actor::getDeltaTime();
    scale(mAdditionalVelocity,
          botw::abi::call<f32>(kPow, static_cast<f32>(*detail::ptrOf(mAdditionalPosReduceRatio_s)),
                               delta_time));
    botw::GuestLocal<sead::Vector3f> velocity{};
    botw::abi::call<void>(kGetVelocity, controller, velocity.ptr());
    botw::GuestLocal<sead::Vector3f> new_velocity(add(*velocity, mAdditionalVelocity));
    botw::abi::call<void>(kSetVelocity, controller, new_velocity.ptr());

    scale(mAdditionalAngularVelocity,
          botw::abi::call<f32>(
              kPow, static_cast<f32>(*detail::ptrOf(mAdditionalAngleReduceRatio_s)), delta_time));
    botw::GuestLocal<sead::Vector3f> angular_velocity{};
    botw::abi::call<void>(kGetAngularVelocity, controller, angular_velocity.ptr());
    botw::GuestLocal<sead::Vector3f> new_angular_velocity(
        add(*angular_velocity, mAdditionalAngularVelocity));
    botw::abi::call<void>(kSetAngularVelocity, controller, new_angular_velocity.ptr());

    if (botw::abi::call<s32>(kIsAffectedByWater, this) == 0)
        return;

    if (controller->isSinking()) {
        const f32 mass = botw::abi::call<f32>(kGetMass, controller);
        botw::GuestLocal<sead::Vector3f> impulse(
            sead::Vector3f{0.0f * mass, kSinkVelocity * mass, 0.0f * mass});
        botw::abi::call<void>(kApplyImpulse, controller, impulse.ptr());
    }

    botw::GuestLocal<sead::Vector3f> impulse(controller->mWaterFlow);
    scale(*impulse, actor::getDeltaTime());
    scale(*impulse, botw::abi::call<f32>(kGetMass, controller));
    scale(*impulse, *detail::ptrOf(mWaterEffectSpeedRate_s));
    botw::abi::call<void>(kApplyImpulse, controller, impulse.ptr());
}

void WaterFloatWaitEx::leave_() { botw::abi::tail_call<void>(0x0245f7c0u, this); }

void WaterFloatWaitEx::loadParams_() {
    botw::abi::call<void>(0x0245f7c4u, this); // uking::action::WaterFloatWait::loadParams_
    getStaticParam(&mAdditionalPosReduceRatio_s, "AdditionalPosReduceRatio");
    getStaticParam(&mAdditionalAngleReduceRatio_s, "AdditionalAngleReduceRatio");
    getStaticParam(&mAdditionalVelocityMax_s, "AdditionalVelocityMax");
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
}

BOTW_EXPORT(0x02460470, &WaterFloatWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245fc48, &WaterFloatWaitEx::init_);
BOTW_EXPORT(0x0245fc4c, &WaterFloatWaitEx::enter_);
BOTW_EXPORT(0x0245ff88, &WaterFloatWaitEx::calc_);
BOTW_EXPORT(0x024602d0, &WaterFloatWaitEx::leave_);
BOTW_EXPORT(0x024602d4, &WaterFloatWaitEx::loadParams_);

} // namespace uking::action
