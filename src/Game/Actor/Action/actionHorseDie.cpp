// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseDie.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct HorseDieActorView {
    BOTW_PAD(0x00, 0x73c);
    be<f32> mVal73c{};
    BOTW_PAD(0x740, 0x28);
    be<u8> mFlags768{};
    BOTW_PAD(0x769, 0x317);
    u8 mSubA80[0x4]{};
};
BOTW_CHECK_OFFSET(HorseDieActorView, mVal73c, 0x73c);
BOTW_CHECK_OFFSET(HorseDieActorView, mFlags768, 0x768);
BOTW_CHECK_OFFSET(HorseDieActorView, mSubA80, 0xa80);

struct HorseDieCompView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags100{};
};
BOTW_CHECK_OFFSET(HorseDieCompView, mFlags100, 0x100);

} // namespace

void HorseDie::leave_() {
    if (auto* horse = dynamicCastActor<HorseDieActorView, 0x10487250u, 0x1048724cu, 0x1006bb40u>(
            detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x02b0bc7cu, horse->mSubA80);
        horse->mVal73c = 0.10000000149011612f;
        horse->mFlags768 = static_cast<u8>((static_cast<u8>(horse->mFlags768) & ~8u) | 0x10u);
    }
    botw::abi::call<void>(0x02c1a484u, detail::ptrOf(mActor));
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a064u, phys);
    }
    botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
    if (auto* comp = detail::vcallAt<HorseDieCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c)) {
        comp->mFlags100 = static_cast<u32>(comp->mFlags100) & ~0x200u;
    }
}

bool HorseDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489420u, 0x10489424u, 0x1006bb10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006bb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006baf0u>>(type);
}

bool HorseDie::init_(sead::Heap* heap) { return true; }

void HorseDie::loadParams_() {
    getStaticParam(&mDyingFrames_s, "DyingFrames");
    getStaticParam(&mCheckIfStable_s, "CheckIfStable");
    getStaticParam(&mASName_s, "ASName");
}

bool HorseDie::handleMessage_(const ksys::Message* message) {
    constexpr u32 kResurrectMessage = 0x0380001cu;
    constexpr u32 kResurrect = 0x0227eee4u;
    if (actor::getMessageType(message) != kResurrectMessage)
        return false;
    botw::abi::call<void>(kResurrect, this);
    return true;
}

BOTW_EXPORT(0x0227f64c, &HorseDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227f708, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227ed4c, &HorseDie::init_);
BOTW_EXPORT(0x0227f328, &HorseDie::leave_);
BOTW_EXPORT(0x0227f458, &HorseDie::loadParams_);
BOTW_EXPORT(0x0227f4ec, &HorseDie::handleMessage_);

} // namespace uking::action
