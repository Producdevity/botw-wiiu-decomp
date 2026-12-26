// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonMoveReset.h"
#include "Game/Actor/Action/dungeonMoveHelpers.h"

namespace uking::action {

void DungeonMoveReset::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getDynamicParam(&mDynMoveSpeed_d, "DynMoveSpeed");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
}

bool DungeonMoveReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ef4u, 0x10486ef8u, 0x1000d384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d364u>>(type);
}

void DungeonMoveReset::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetDistance = 0x03c6fd44u;
    (void)params;
    auto* dungeon = getDungeonTransform();
    mSpeed = *detail::ptrOf(mDynMoveSpeed_d);
    DungeonHome home(detail::ptrOf(mActor));
    if (dungeon != nullptr)
        mCurrentPos = home.getMovedPosition(dungeon, mPart, mPartId);
    const f32 home_distance = botw::abi::call<f32>(kGetDistance, &mCurrentPos, &home.getPosition());
    const f32 max_distance = *detail::ptrOf(mDynMoveDis_d);
    const f32 distance = home_distance > max_distance ? max_distance : home_distance;
    mMovedDistance = 0.0f;
    mField4c = 0;
    mTargetPos.x = mCurrentPos.x + home.getUp().x * -distance;
    mTargetPos.y = mCurrentPos.y + home.getUp().y * -distance;
    mTargetPos.z = mCurrentPos.z + -(home.getUp().z * distance);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02077430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020778e0, &DungeonMoveReset::loadParams_);
BOTW_EXPORT(0x02077e48, &DungeonMoveReset::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02077504, &DungeonMoveReset::enter_);

} // namespace uking::action
