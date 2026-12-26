// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSandwormTeraPach.h"
#include "Game/Actor/Behavior/behaviorCommon.h"
#include "math/seadVector.h"

#include <cmath>

namespace uking::behavior {

SandwormTeraPach* SandwormTeraPach::construct(SandwormTeraPach* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SandwormTeraPach*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(SandwormTeraPach)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017fe10u);
        auto* bone = &self->mBoneName;
        if (!bone)
            bone = botw::abi::call<sead::SafeString*>(kOperatorNew, 8u);
        if (bone) {
            bone->mStringTop = gptr<const char>::from_raw(0x10263a00u);
            bone->mVtable = gptr<const void>::from_raw(0x10263910u);
        }
        botw::abi::call<void>(0x039886b4u, &self->mState);
        self->mRate = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SandwormTeraPach::destroy(SandwormTeraPach* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mState, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SandwormTeraPach::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 init_rate = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017fdf0u));
    mRate = init_rate;
    auto* actor = actorView(mActor);
    botw::GuestLocal<sead::Vector3f> pos(actor->getPosition());

    auto* bone = detail::fieldPtr<BoneKey>(&mState[0], 0);
    if (auto* model = detail::ptrOf(actor->mModel)) {
        botw::abi::call<void>(0x0398863cu, &mState[4], model, &mBoneName);
        if (bone->isValid()) {
            *pos = getTranslation(getBoneWorldMtx(model, *bone));
        }
    } else {
        bone->mModelUnitIndex = -1;
        bone->mBoneIndex = -1;
    }

    auto* worm = dynamicCast<ActorView, RuntimeType{0x10488d50u, 0x1048a3b0u, 0x1017fde0u}>(
        actorView(mActor));
    if (worm != nullptr)
        botw::abi::call<void>(0x02480d60u, worm, pos.ptr());
#endif
}

void SandwormTeraPach::calc() {
#if BOTW_GUEST_LAYOUT
    static constexpr u32 kPowf = 0x0421067cu;
    static constexpr f32 kRemainingPerFrame = 0.9f;

    auto* worm = dynamicCast<ActorView, RuntimeType{0x10488d50u, 0x1048a3b0u, 0x1017fde0u}>(
        actorView(mActor));
    if (worm == nullptr)
        return;

    const u32 mode = detail::readField<u32>(worm, 0xf98);
    const bool is_released =
        mode != 1u && (mode == 2u || detail::readField<u32>(worm, 0xf94) == 4u);
    const f32 step = 1.0f - botw::abi::call<f32>(kPowf, kRemainingPerFrame, getDeltaTime());
    const f32 rate = mRate;
    mRate = is_released ? -std::fma(rate, step, -rate) : std::fma(1.0f - rate, step, rate);

    const sead::Vector3f position = worm->getPosition();
    sead::Vector3f target = position;
    const auto* model = detail::ptrOf(worm->mModel);
    const auto* bone = detail::fieldPtr<const BoneKey>(&mState[0], 0);
    if (model != nullptr && bone->isValid())
        target = getTranslation(getBoneWorldMtx(model, *bone));

    const f32 blend = mRate;
    const auto lerp = [blend](f32 from, f32 to) { return from + (to - from) * blend; };
    botw::GuestLocal<sead::Vector3f> pach(sead::Vector3f{
        lerp(position.x, target.x), lerp(position.y, target.y), lerp(position.z, target.z)});
    botw::abi::call<void>(0x02480c5cu, worm, pach.ptr());
#endif
}

BOTW_EXPORT(0x029d1610, &SandwormTeraPach::construct);
BOTW_EXPORT(0x029d16b8, &SandwormTeraPach::destroy);
BOTW_EXPORT(0x029d1714, &SandwormTeraPach::enter);
BOTW_EXPORT(0x029d1898, &SandwormTeraPach::calc);

} // namespace uking::behavior
