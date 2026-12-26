// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStrangeBeacon.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

bool isTargetActive(void* link) {
    if (link == nullptr)
        return false;
    actor::ActorAccess target;
    botw::abi::call<void>(0x03138570u, link, target.ptr());
    return target.hasProc() && botw::abi::call<u32>(0x030e0facu, target.ptr()) != 0u;
}

} // namespace

StrangeBeacon* StrangeBeacon::construct(StrangeBeacon* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StrangeBeacon*>(detail::allocObject(0x38u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100aab78u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    for (s32 off = 0x28; off <= 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

bool StrangeBeacon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9d0u, 0x1048a9d4u, 0x100aab3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aab2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aab1cu>>(type);
}

bool StrangeBeacon::init_(sead::Heap* heap) { return true; }

void StrangeBeacon::loadParams_() {
    getStaticParam(&mSaveFlag_s, "SaveFlag");
    getStaticParam(&mCalcStartFlag_s, "CalcStartFlag");
    getStaticParam(&mKeyName_s, "KeyName");
}

void StrangeBeacon::calc_() {
    constexpr u32 kIsEffectActive = 0x0383f634u;
    constexpr u32 kFadeEffect = 0x0383f67cu;
    constexpr u32 kStartEffect = 0x0383e968u;
    constexpr u32 kGetFlag = 0x02e1cc84u;
    auto* effect = &mBeaconEffect;
    const auto start_effect = [&] {
        mKeyName_s.callAssureTermination();
        botw::abi::call<void>(kStartEffect, detail::ptrOf(mActor), mKeyName_s.cstr(), 2, effect);
    };
    if (isTargetActive(botw::abi::call<void*>(0x024030c8u, this))) {
        if (botw::abi::call<u32>(kGetFlag, &mSaveFlag_s, 0) == 0u)
            botw::abi::call<void>(kFadeEffect, effect);
        else if (botw::abi::call<u32>(kIsEffectActive, effect) == 0u)
            start_effect();
        return;
    }
    if (botw::abi::call<u32>(0x03399fdcu, detail::ptrOf(mActor)) != 0u) {
        if (botw::abi::call<u32>(kIsEffectActive, effect) != 0u)
            botw::abi::call<void>(kFadeEffect, effect);
    } else if (botw::abi::call<u32>(kIsEffectActive, effect) == 0u &&
               botw::abi::call<u32>(0x03399b54u, detail::ptrOf(mActor)) == 0u) {
        start_effect();
    }
}

BOTW_EXPORT(0x02402f44, &StrangeBeacon::construct);
BOTW_EXPORT(0x024034c4, &StrangeBeacon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0240306c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024030c0, &StrangeBeacon::init_);
BOTW_EXPORT(0x02403350, &StrangeBeacon::loadParams_);
BOTW_EXPORT(0x024031d0, &StrangeBeacon::calc_);

} // namespace uking::action
