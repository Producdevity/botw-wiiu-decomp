// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestIronBallAttack.h"

#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct IronBallParamPackStorage {
    u8 raw[0x684];
};

[[maybe_unused]] f32 ppcInvSqrt(f32 x) {
    const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(x)));
    return std::fmaf(-(r0 * r0), x, 3.0f) * (r0 * 0.5f);
}

} // namespace

bool PriestIronBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5dcu, 0x1048d5d8u, 0x10143d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143d8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143d7cu>>(type);
}

bool PriestIronBallAttack::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void PriestIronBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<IronBallParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02844378u);
    fieldAt<be<s32>>(pack.ptr(), 0x680u) = 0;

    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x10143dd4u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), target_key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x10143dccu>("投擲"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));

    const auto* actor = actorView(rawPtr(mActor));
    if (void* body = rawPtr(actor->mFieldF4)) {
        botw::GuestLocal<sead::Vector3f> target_pos(*rawPtr(mTargetPos_d));
        botw::GuestLocal<sead::Vector3f> actor_pos;
        actor_pos->x = actor->mPosX;
        actor_pos->y = actor->mPosY;
        actor_pos->z = actor->mPosZ;

        const f32 noise = *rawPtr(mNoise_s);
        botw::GuestLocal<sead::Vector3f> pitch_min;
        pitch_min->x = *rawPtr(mShootPitchMin_s);
        pitch_min->y = -1.5707963705062866f;
        pitch_min->z = 0.0f;

        botw::GuestLocal<sead::Vector3f> pitch_max;
        pitch_max->x = *rawPtr(mShootPitchMax_s);
        pitch_max->y = 1.5707963705062866f;
        pitch_max->z = 0.0f;

        f32 fx = fieldAt<be<f32>>(actor, 0x200u);
        f32 fy = fieldAt<be<f32>>(actor, 0x210u);
        f32 fz = fieldAt<be<f32>>(actor, 0x220u);
        const f32 len_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (len_sq > 0.0f) {
            const f32 inv = ppcInvSqrt(len_sq);
            fx *= inv;
            fy *= inv;
            fz *= inv;
        }
        botw::GuestLocal<sead::Vector3f> fwd;
        fwd->x = fx;
        fwd->y = fy;
        fwd->z = fz;

        botw::GuestLocal<sead::Vector3f> grav;
        botw::abi::call<void>(0x02b6659cu, grav.ptr(), rawPtr(mActor));
        const f32 grav_y = static_cast<f32>(grav->y) * (1.0f / 900.0f);

        botw::GuestLocal<sead::Vector3f> vel;
        botw::abi::call<void>(0x02953edcu, vel.ptr(), target_pos.ptr(), actor_pos.ptr(), fwd.ptr(),
                              pitch_min.ptr(), pitch_max.ptr(), static_cast<f32>(*rawPtr(mSpeed_s)),
                              grav_y, noise);

        botw::GuestLocal<sead::Vector3f> scaled_vel;
        scaled_vel->x = static_cast<f32>(vel->x) * 30.0f;
        scaled_vel->y = static_cast<f32>(vel->y) * 30.0f;
        scaled_vel->z = static_cast<f32>(vel->z) * 30.0f;
        botw::abi::call<void>(0x03489708u, body, scaled_vel.ptr(),
                              std::numeric_limits<f32>::epsilon());
    }

    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02844414u, 0u, 0u);
}

void PriestIronBallAttack::leave_() {}

void PriestIronBallAttack::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getStaticParam(&mNoise_s, "Noise");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028447f4, &PriestIronBallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02843c3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02843c90, &PriestIronBallAttack::init_);
BOTW_EXPORT(0x02843c98, &PriestIronBallAttack::enter_);
BOTW_EXPORT(0x02844090, &PriestIronBallAttack::leave_);
BOTW_EXPORT(0x02844094, &PriestIronBallAttack::loadParams_);

} // namespace uking::ai
