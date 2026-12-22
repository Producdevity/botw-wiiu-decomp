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

BeeSwarmNormal* BeeSwarmNormal::construct(BeeSwarmNormal* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<BeeSwarmNormal*>(kOperatorNew, 0x30cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100d3d20u);
    self->mSwarm = nullptr;

    fieldAt<be<u32>>(self, 0x2c8u) = 0x100d3c28u;
    botw::abi::call<void>(0x0378dca0u, self->mMessageHandler);
    fieldAt<be<s32>>(self, 0x2b4u) = -1;
    fieldAt<be<s32>>(self, 0x2b8u) = -1;
    fieldAt<be<u32>>(self, 0x2bcu) = 0u;
    fieldAt<be<u32>>(self, 0x2c0u) = 0u;
    self->mIsActive = 0u;
    fieldAt<be<u32>>(self, 0x2c8u) = 0x101acea0u;

    botw::abi::call<void>(0x0378dca0u, self->mEffectParam);
    botw::abi::call<void>(0x0378dca0u, self->mEffectParam + 0x0cu);
    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<sead::Vector3f>(self, 0x2e4u) = zero_vec;
    self->mReceivedPos = zero_vec;
    fieldAt<be<u32>>(self, 0x2fcu) = 0u;
#else
    (void)arg;
#endif
    return self;
}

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

bool BeeSwarmNormal::handleMessage_(const ksys::Message& msg) {
    const u8 active_flag = mIsActive;
    if (botw::abi::call<bool>(0x02b3361cu, mMessageHandler, &msg)) {
        auto copyF32 = [](f32 v) { return static_cast<f32>(static_cast<f64>(v)); };
        const f32 z = copyF32(mReceivedPos.z);
        const f32 x = copyF32(mReceivedPos.x);
        const f32 y = copyF32(mReceivedPos.y);
        mInitPos.x = x;
        mInitPos.y = y;
        mInitPos.z = z;
        if (active_flag != 1u) {
            botw::abi::call<void>(0x0294e1d0u, rawPtr(mActor), mEffectParam, 0u, 0u);
        }
        return true;
    }
    return botw::abi::call<bool>(0x025c6f80u, this, &msg);
}

BOTW_EXPORT(0x0250efe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250f020, &aiPostLeave);
BOTW_EXPORT(0x0250f04c, &BeeSwarmNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250e260, &BeeSwarmNormal::construct);
BOTW_EXPORT(0x0250e4c0, &BeeSwarmNormal::init_);
BOTW_EXPORT(0x0250e8c8, &BeeSwarmNormal::loadParams_);
BOTW_EXPORT(0x0250e8cc, &BeeSwarmNormal::handleMessage_);

} // namespace uking::ai
