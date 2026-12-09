// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaFlyUp.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cdcu, 0x10485cd8u, 0x100c8030u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

} // namespace

bool AirOctaFlyUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1ccu, 0x1048b1d0u, 0x100c8020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8000u>>(type);
}

bool AirOctaFlyUp::init_(sead::Heap* heap) { return true; }

void AirOctaFlyUp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* data = botw::abi::call<void*>(0x024c4b34u, this)) {
        fieldAt<be<f32>>(data, 0xD8u) = 0.0f;
        botw::abi::call<void>(0x024c4674u, data);
    }
    fieldAt<be<f32>>(this, 0x2Cu) = fieldAt<be<f32>>(rawPtr(mActor), 0x214u);
    aiChangeChildRaw(this, rodataStr<0x100c8054u>("開始"));
}

void AirOctaFlyUp::leave_() {
    if (void* data = botw::abi::call<void*>(0x024c4b34u, this)) {
        const f32 next_height = fieldAt<be<f32>>(data, 0xDCu) + *mTargetDistance_d;
        fieldAt<be<f32>>(data, 0xD8u) = 0.0f;
        fieldAt<be<f32>>(data, 0xDCu) = next_height;
        botw::abi::call<void>(0x024c4674u, data);
    }
}

void AirOctaFlyUp::loadParams_() {
    getStaticParam(&mFlyUpDuration_s, "FlyUpDuration");
    getDynamicParam(&mTargetDistance_d, "TargetDistance");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c56ec, &AirOctaFlyUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c4ad8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c4b2c, &AirOctaFlyUp::init_);
BOTW_EXPORT(0x024c4bb8, &AirOctaFlyUp::enter_);
BOTW_EXPORT(0x024c5140, &AirOctaFlyUp::leave_);
BOTW_EXPORT(0x024c5198, &AirOctaFlyUp::loadParams_);
} // namespace uking::ai
