// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkNormalRoot.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

void resetMessageSlot(WolfLinkNormalRoot::LinkSlot& slot) {
    slot.mHasMessage = 0u;
    botw::abi::call<void>(0x0378da14u, &slot);
    virtualCall<void>(&slot, 0x20u, 2u);
}

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x10175f80u;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

WolfLinkNormalRoot* WolfLinkNormalRoot::construct(WolfLinkNormalRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WolfLinkNormalRoot*>(kOperatorNew, 0x140u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101762b8u);

    for (u32 off = 0x20u; off <= 0x44u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    initLinkSlot(self, 0x48u, 0x101ad020u);
    fieldAt<be<u32>>(self, 0x6cu) = 0x01800025u;
    fieldAt<u8>(self, 0x70u) = 0u;

    initLinkSlot(self, 0x74u, 0x101ad020u);
    fieldAt<be<u32>>(self, 0x98u) = 0x01800024u;
    fieldAt<u8>(self, 0x9cu) = 0u;

    initLinkSlot(self, 0xa0u, 0x101ad7e8u);
    fieldAt<be<u32>>(self, 0xc4u) = 0u;

    initLinkSlot(self, 0xc8u, 0x10175fe0u);

    initVec3(self, 0xecu, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0xf8u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x104u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x110u, 0.0f, 0.0f, 0.0f);

    fieldAt<be<u32>>(self, 0x11cu) = 0u;
    fieldAt<be<u32>>(self, 0x120u) = 4u;
    fieldAt<be<u32>>(self, 0x124u) = 0u;
    fieldAt<be<u32>>(self, 0x128u) = 0u;
    fieldAt<u8>(self, 0x12cu) = 0u;
    fieldAt<u8>(self, 0x12du) = 0u;

    botw::abi::call<void>(0x04211384u, reinterpret_cast<u8*>(self) + 0x130u, 0xcu);
    initVec3(self, 0x130u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x13cu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool WolfLinkNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e374u, 0x1048e370u, 0x10175f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175f40u>>(type);
}

bool WolfLinkNormalRoot::init_(sead::Heap* heap) {
    (void)heap;
    mField12c = 0u;
    mField12d = 0u;
    using WolfType = sead::RuntimeTypeInfo::TypeNode<0x10488100u, 0x10488104u, 0x10175fd0u>;
    auto* wolf = dynamicCast<WolfType>(rawPtr(mActor), 0xe8u);
    mWolfActor = wolf;
    if (!wolf)
        return false;
    auto* param_handler = rawPtr(actorView(wolf)->mParamHandler);
    if (!param_handler)
        return false;
    auto* gparam = rawPtr(param_handler->mGParamList);
    if (!gparam)
        return false;
    auto* obj = getGParamListObj(gparam, 73u);
    mWolfParamObj = obj;
    if (!obj)
        return false;
    auto* awareness = rawPtr(actorView(rawPtr(mActor))->mAwareness);
    mAwareness = awareness;
    return awareness != nullptr;
}

void WolfLinkNormalRoot::loadParams_() {
    getStaticParam(&mShiekSensorLeadDistance_s, "ShiekSensorLeadDistance");
    getStaticParam(&mShiekSensorGoalTolerance_s, "ShiekSensorGoalTolerance");
    getStaticParam(&mShiekSensorTargetFowardOffset_s, "ShiekSensorTargetFowardOffset");
    getStaticParam(&mBattleAggressionRange_s, "BattleAggressionRange");
    getStaticParam(&mHowlAtEnemyRange_s, "HowlAtEnemyRange");
    getStaticParam(&mUtilityWantsToHunt_s, "UtilityWantsToHunt");
    getStaticParam(&mWarpToPlayerDistance_s, "WarpToPlayerDistance");
}

bool WolfLinkNormalRoot::handleMessage_(const ksys::Message& message) {
    const u32 state = static_cast<u32>(mState);
    const bool is_interruptible = state == 0u || state == 3u ||
                                  (state >= 5u && (state <= 6u || (state >= 13u && state <= 15u)));

    if (botw::abi::call<u32>(0x02b343fcu, &mSlot0, &message) != 0u) {
        if (is_interruptible)
            resetMessageSlot(mSlot0);
        return true;
    }
    if (botw::abi::call<u32>(0x02b343fcu, &mSlot1, &message) != 0u) {
        if (is_interruptible)
            resetMessageSlot(mSlot1);
        return true;
    }
    if (botw::abi::call<u32>(0x02b38214u, &mSlot2, &message) != 0u) {
        if (is_interruptible)
            resetMessageSlot(mSlot2);
        return true;
    }

    if (msgType(message) != 0u)
        return false;

    mSlot3.mHasMessage = 1u;
    const void* sender = msgSender(message);
    std::memcpy(mSlot3.mSender.data(), sender, sizeof(mSlot3.mSender));
    if (is_interruptible) {
        resetMessageSlot(mSlot3);
        return true;
    }

    const f32 dz = static_cast<f32>(mTargetPos.z) - static_cast<f32>(mWolfPos.z);
    const f32 dx = static_cast<f32>(mTargetPos.x) - static_cast<f32>(mWolfPos.x);
    const f32 c_zero = static_cast<f32>(botw::global_at<be<f32>, 0x10176000u>());
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    const f32 inv_dist = (dist_sq > c_zero) ? invSqrt(dist_sq) : c_zero;
    const f32 dist = inv_dist * dist_sq;
    const f32 speed = static_cast<f32>(botw::global_at<be<f32>, 0x101762a4u>());
    const f32 base_time = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mWolfParamObj), 0x33cu));
    const f32 duration = static_cast<f32>(toS32(base_time + dist / speed));

    void* wolf = rawPtr(mWolfActor);
    fieldAt<be<f32>>(wolf, 0xf3cu) = duration;
    fieldAt<be<f32>>(wolf, 0xf40u) = duration;
    fieldAt<be<u32>>(wolf, 0xf44u) = botw::global_at<be<u32>, 0x10176028u>();
    fieldAt<be<u16>>(wolf, 0x1014u) =
        static_cast<u16>(static_cast<u16>(fieldAt<be<u16>>(wolf, 0x1014u)) | 0x4000u);
    return true;
}

BOTW_EXPORT(0x029944f8, &WolfLinkNormalRoot::construct);
BOTW_EXPORT(0x02994aa4, &WolfLinkNormalRoot::init_);
BOTW_EXPORT(0x02999ea8, &WolfLinkNormalRoot::handleMessage_);
BOTW_EXPORT(0x0299a7ac, &WolfLinkNormalRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02999d94, &WolfLinkNormalRoot::loadParams_);

} // namespace uking::ai
