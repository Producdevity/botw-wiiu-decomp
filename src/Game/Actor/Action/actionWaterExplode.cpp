// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterExplode.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WaterExplode::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
}

bool WaterExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af44u, 0x1048af40u, 0x100bacbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bacacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bac9cu>>(type);
}

void WaterExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kShootWater = 0x0245c4c8u;
    constexpr u32 kRotateY = 0x037ce568u;
    constexpr u32 kUpDir = 0x10549de8u;
    constexpr f32 kDegToRad = 0.0174532924f;
    constexpr f32 kThirdOfTurn = 2.09439516f;
    botw::abi::call<void>(kShootWater, this, detail::globalPtr<const sead::Vector3f>(kUpDir));
    const f32 scale = detail::invSqrt(2.0f);
    botw::GuestLocal<sead::Vector3f> dir(0.0f, scale, scale);
    const f32 angle = actor::globalRandom()->getF32() * 360.0f * kDegToRad;
    botw::abi::call<void>(kRotateY, dir.ptr(), angle);
    botw::abi::call<void>(kShootWater, this, dir.ptr());
    for (u32 i = 0; i < 2; ++i) {
        botw::abi::call<void>(kRotateY, dir.ptr(), kThirdOfTurn);
        botw::abi::call<void>(kShootWater, this, dir.ptr());
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0245c3fc, &constructAction<WaterExplode, 0x100bad0cu>);
BOTW_EXPORT(0x0245c46c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0245c6f8, &WaterExplode::loadParams_);
BOTW_EXPORT(0x0245c84c, &WaterExplode::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0245c5bc, &WaterExplode::enter_);

} // namespace uking::action
