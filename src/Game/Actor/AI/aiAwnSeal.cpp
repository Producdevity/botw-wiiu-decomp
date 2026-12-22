// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAwnSeal.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct AwnSensorView {
    BOTW_PAD(0x00, 0x34);
    u8 mFlag34{};
};
BOTW_CHECK_OFFSET(AwnSensorView, mFlag34, 0x34);

struct AwnSub38cView {
    BOTW_PAD(0x00, 0x1c4);
    gptr<AwnSensorView> mSensors[4]{};
};
BOTW_CHECK_OFFSET(AwnSub38cView, mSensors, 0x1c4);

struct AwnActorView {
    BOTW_PAD(0x00, 0x38c);
    gptr<AwnSub38cView> mSub38c{};
};
BOTW_CHECK_OFFSET(AwnActorView, mSub38c, 0x38c);

} // namespace

void AwnSeal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSealedSight_s, "SealedSight");
    getStaticParam(&mSealedHearing_s, "SealedHearing");
    getStaticParam(&mSealedTerror_s, "SealedTerror");
    getStaticParam(&mSealedWorry_s, "SealedWorry");
}

bool AwnSeal::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x025c2384u, this, heap); }

void AwnSeal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, this, params);
    mPrevChild = vcallGetCurrentChild();
    auto* actor = reinterpret_cast<AwnActorView*>(rawPtr(mActor));
    if (auto* sub38c = rawPtr(actor->mSub38c)) {
        u8 mask = 0u;
        mSealMask = 0u;
        for (u32 i = 0; i < 4u; ++i) {
            if (auto* sensor = rawPtr(sub38c->mSensors[i])) {
                if (sensor->mFlag34 != 0u) {
                    mask |= static_cast<u8>(1u << i);
                    mSealMask = mask;
                }
            }
        }
    }
    botw::abi::call<void>(0x02507b78u, this);
}

bool AwnSeal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b558u, 0x1048b55cu, 0x100d256cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100d255cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d254cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d253cu>>(type);
}

BOTW_EXPORT(0x02507e5c, &AwnSeal::loadParams_);

BOTW_EXPORT(0x02507b20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02507b74, &AwnSeal::init_);
BOTW_EXPORT(0x02507c28, &AwnSeal::enter_);
BOTW_EXPORT(0x02508008, &AwnSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
