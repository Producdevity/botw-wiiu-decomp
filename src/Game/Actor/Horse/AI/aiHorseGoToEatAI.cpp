// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseGoToEatAI.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

bool HorseGoToEatAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901bcu, 0x10492d24u, 0x102a9f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102a9f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9ef8u>>(type);
}

bool HorseGoToEatAI::init_(sead::Heap* heap) { return true; }

void HorseGoToEatAI::calc_() {
    if (aiIsCurrentChildRaw(this, rodataStr<0x102a9f7cu>("移動"))) {
        if (static_cast<f32>(static_cast<s32>(*rawPtr(mTimeoutFrame_s))) > 0.0f) {
            botw::abi::call<void>(0x0379241cu, &mTimer28, 1.0f);
            if (static_cast<f32>(mTimer28) >
                static_cast<f32>(static_cast<s32>(*rawPtr(mTimeoutFrame_s)))) {
                aiSetFailed(this);
                return;
            }
        }
        if (botw::abi::call<u32>(0x0378da88u, rawPtr(mTargetActor_d)) == 0u) {
            aiSetFailed(this);
            return;
        }
    }

    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0Cu, 4u) == 0u && virtualCall<u32>(child, 0x0Cu, 3u) == 0u) {
        virtualCall<void>(child, 0x0Cu, 5u);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x102a9f7cu>("移動"))) {
        if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u) {
            botw::GuestLocal<InlineParamPackStorage> pack;
            botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x032d7c9cu);
            pack->mCount = 0;

            botw::GuestLocal<sead::SafeString> key(rodataStr<0x102a9f84u>("TargetActor"));
            botw::abi::call<void>(0x030ec8d0u, pack.ptr(), rawPtr(mTargetActor_d), key.ptr(), -1);
            aiChangeChildRaw(this, rodataStr<0x102a9f90u>("食べる"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
            botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x032d7d38u, 0u, 0u);
        } else {
            aiSetFailed(this);
        }
    } else if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u) {
        aiSetFinished(this);
    } else {
        aiSetFailed(this);
    }
}

void HorseGoToEatAI::loadParams_() {
    getStaticParam(&mTimeoutFrame_s, "TimeoutFrame");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x032d7fcc, &HorseGoToEatAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d74f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032d7548, &HorseGoToEatAI::init_);
BOTW_EXPORT(0x032d7748, &HorseGoToEatAI::calc_);
BOTW_EXPORT(0x032d7a94, &HorseGoToEatAI::loadParams_);

} // namespace uking::ai
