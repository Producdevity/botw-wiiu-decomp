#include "Game/Actor/AI/aiBeeSwarmNormal.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool BeeSwarmNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5f8u, 0x1048b5fcu, 0x100d3c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100d3c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3be8u>>(type);
}

namespace {

using SwarmTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104879bcu, 0x104879c8u, 0x100d3c88u>;

constexpr u32 kEnemyNormalInit = 0x025c2384u;
constexpr u32 kActorVptrOffset = 0xE8;
constexpr u32 kActorMtxOffset = 0x1F8;

} // namespace

bool BeeSwarmNormal::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(kEnemyNormalInit, this, heap))
        return false;
    mSwarm = dynamicCast<SwarmTypeNode>(rawPtr(mActor), kActorVptrOffset);
    const auto* actor = rawPtr(mActor);
    mInitPos.x = fieldAt<be<f32>>(actor, kActorMtxOffset + 0x0C);
    mInitPos.y = fieldAt<be<f32>>(actor, kActorMtxOffset + 0x1C);
    mInitPos.z = fieldAt<be<f32>>(actor, kActorMtxOffset + 0x2C);
    return true;
}

void BeeSwarmNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x0250efe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250f020, &aiPostLeave);
BOTW_EXPORT(0x0250f04c, &BeeSwarmNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250e4c0, &BeeSwarmNormal::init_);
BOTW_EXPORT(0x0250e8c8, &BeeSwarmNormal::loadParams_);

} // namespace uking::ai
