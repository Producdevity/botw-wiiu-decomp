// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <array>
#include <limits>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiMagneStickRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void MagneStickRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mField44 = 0u;
    aiChangeChildRaw(this, rodataStr<0x10125c74u>("通常"));
    mTimerMax = 1.0f;
    mTimerState = -1.0f;
    mTimer = 1.0f;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return;
    auto* body = rawPtr(actorView(actor)->mFieldF4);
    if (!body)
        return;

    botw::GuestLocal<sead::SafeString> sensor_body(rodataStr<0x10125c8cu>("SensorBody"));
    botw::GuestLocal<sead::SafeString> entity_sensor(rodataStr<0x10125c7cu>("EntitySensor"));
    virtualCall<void>(entity_sensor.ptr(), 0x4u, 2u);
    virtualCall<void>(sensor_body.ptr(), 0x4u, 2u);
    mSensorHandle =
        botw::abi::call<u32>(0x037a7f44u, actor, entity_sensor->cstr(), sensor_body->cstr());

    constexpr f32 kMax = std::numeric_limits<f32>::max();
    botw::GuestLocal<std::array<be<f32>, 6>> aabb;
    (*aabb)[0] = kMax;
    (*aabb)[1] = kMax;
    (*aabb)[2] = kMax;
    (*aabb)[3] = -kMax;
    (*aabb)[4] = -kMax;
    (*aabb)[5] = -kMax;
    botw::abi::call<void>(0x0348c6c4u, body, aabb.ptr());
    mBodyHeight = static_cast<f32>((*aabb)[5]) - static_cast<f32>((*aabb)[2]);
    mField48 = botw::abi::call<f32>(0x03488c2cu, body);
    mField4c = botw::abi::call<f32>(0x03488c5cu, body);
    const u32 ignore = static_cast<u32>(*reinterpret_cast<const u8*>(rawPtr(mIgnoreObstacle_m)));
    botw::abi::call<void>(0x02c1b560u, actor, ignore);
}

void MagneStickRoot::leave_() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463748u>()))
        botw::abi::call<void>(0x02a19a0cu, mgr, rawPtr(mActor));
}

void MagneStickRoot::loadParams_() {
    getStaticParam(&mDefaultConnectionDistance_s, "DefaultConnectionDistance");
    getStaticParam(&mCollideRadiusFactor_s, "CollideRadiusFactor");
    getMapUnitParam(&mCollideRadius_m, "CollideRadius");
    getMapUnitParam(&mJoinSystemGroup_m, "JoinSystemGroup");
    getMapUnitParam(&mRegistFromBeginning_m, "RegistFromBeginning");
    getMapUnitParam(&mIgnoreObstacle_m, "IgnoreObstacle");
    getAITreeVariable(&mIsTargetFixedAcceptor_a, "IsTargetFixedAcceptor");
}

bool MagneStickRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbc0u, 0x1048cbc4u, 0x10125c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125c38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10125c28u>>(type);
}

BOTW_EXPORT(0x0275a438, &MagneStickRoot::enter_);
BOTW_EXPORT(0x0275a820, &MagneStickRoot::leave_);
BOTW_EXPORT(0x0275a83c, &MagneStickRoot::loadParams_);

BOTW_EXPORT(0x0275a378, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275c8e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275c928, &MagneStickRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
