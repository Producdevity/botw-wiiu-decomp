// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddSwarmMove.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace {

using SwarmActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104879bcu, 0x104879c8u, 0x100c7788u>;

struct SwarmParamPackStorage {
    u8 raw[0x684];
};

} // namespace

AddSwarmMove* AddSwarmMove::construct(AddSwarmMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AddSwarmMove*>(action::detail::allocObject(0x68u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    action::detail::setVtable(self, 0xc, 0x100c7838u);
    for (s32 off = 0x20; off <= 0x30; off += 4)
        action::detail::writeField<u32>(self, off, 0u);
    action::detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    action::detail::writeGuestPtr(self, 0x38, 0x10263910u);
    action::detail::writeField<u32>(self, 0x3c, 0u);
    action::detail::writeField<u8>(self, 0x40, 0u);

    const u32 f_zero = action::detail::readGlobal<u32>(0x100c7798u);
    for (s32 off = 0x44; off <= 0x5c; off += 4)
        action::detail::writeField<u32>(self, off, f_zero);
    action::detail::writeField<u32>(self, 0x60, 0u);
    action::detail::writeField<u32>(self, 0x64, 0u);
    return self;
}

bool AddSwarmMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b18cu, 0x1048b190u, 0x100c7738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7718u>>(type);
}

bool AddSwarmMove::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void AddSwarmMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<u8>(this, 0x40u) = 0u;

    void* swarm = dynamicCast<SwarmActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (swarm == nullptr ||
        static_cast<f32>(*rawPtr(mSubAccRateMin_s)) > static_cast<f32>(*rawPtr(mSubAccRateMax_s))) {
        aiSetFailed(this);
        return;
    }

    fieldAt<sead::Vector3f>(this, 0x50u) = sead::Vector3f::zero();
    fieldAt<be<f32>>(this, 0x5cu) = 5.0f;
    fieldAt<be<s32>>(this, 0x60u) = 5;
    fieldAt<be<s32>>(this, 0x64u) = 5;

    for (s32 i = 0; i < static_cast<s32>(fieldAt<be<s32>>(swarm, 0xe8cu)); ++i) {
        const u32 count = static_cast<u32>(fieldAt<be<s32>>(swarm, 0xe8cu));
        auto* items = rawPtr(fieldAt<gptr<gptr<void>>>(swarm, 0xe90u));
        void* item = (static_cast<u32>(i) < count) ? rawPtr(items[i]) : rawPtr(items[0]);
        if (item != nullptr) {
            const f32 acc_min = *rawPtr(mSubAccRateMin_s);
            const f32 acc_max = *rawPtr(mSubAccRateMax_s);
            fieldAt<be<f32>>(item, 0x54u) =
                std::fmaf(randomF32(globalRandom()), acc_max - acc_min, acc_min);
        }
    }

    fieldAt<be<f32>>(this, 0x44u) = 0.0f;
    fieldAt<be<f32>>(this, 0x48u) = 0.0f;
    fieldAt<be<f32>>(this, 0x4cu) = 1.0f;
    botw::abi::call<void>(0x02491694u, swarm, &mAnimName_s);

    botw::GuestLocal<SwarmParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x024c28a8u);
    fieldAt<be<s32>>(pack.ptr(), 0x680u) = 0;

    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x100c77b4u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), target_key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x100c77acu>("移動"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x024c2944u, 0u, 0u);
}

void AddSwarmMove::leave_() {}

void AddSwarmMove::loadParams_() {
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubSpeed_s, "SubSpeed");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mIsEndBySensor_s, "IsEndBySensor");
    getStaticParam(&mAnimName_s, "AnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AddSwarmMove::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x024c1da8, &AddSwarmMove::construct);
BOTW_EXPORT(0x024c2bc0, &AddSwarmMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c1f20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c1f74, &AddSwarmMove::init_);
BOTW_EXPORT(0x024c1f7c, &AddSwarmMove::enter_);
BOTW_EXPORT(0x024c2414, &AddSwarmMove::leave_);
BOTW_EXPORT(0x024c2418, &AddSwarmMove::loadParams_);

BOTW_EXPORT(0x024c2c7c, &AddSwarmMove::isFinished);

} // namespace uking::ai
