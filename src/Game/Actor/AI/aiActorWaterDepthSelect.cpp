// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorWaterDepthSelect.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cstring>

namespace uking::ai {

namespace {

constexpr s32 kIsInWaterOffset = 0x437;
constexpr s32 kWaterHeightOffset = 0x474;

} // namespace

namespace detail = uking::action::detail;

namespace {

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void ActorWaterDepthSelect::calc_() {
    if (readRawBool(mOnEnterOnly_s) != 0u)
        return;

    const bool isDeep = isInDeepWater();
    if (readRawBool(mForceDeepChange_s) != 0u && isDeep) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100c6738u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100c6738u, "Deep"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
            return;
        }
    }

    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x34u>(child) == 0)
        return;

    if (isDeep) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100c6738u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100c6738u, "Deep"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
        }
    } else {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100c6740u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100c6740u, "Shallow"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
        }
    }
}

bool ActorWaterDepthSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b144u, 0x1048b148u, 0x100c6714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c66f4u>>(type);
}

bool ActorWaterDepthSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool ActorWaterDepthSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ActorWaterDepthSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

void ActorWaterDepthSelect::loadParams_() {
    getStaticParam(&mDeepDepth_s, "DeepDepth");
    getStaticParam(&mOnEnterOnly_s, "OnEnterOnly");
    getStaticParam(&mForceDeepChange_s, "ForceDeepChange");
}

void ActorWaterDepthSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_deep = isInDeepWater();
    botw::abi::call<void>(
        kAiChangeChildByName, this,
        is_deep ? guestCString(0x100c6728u, "深瀬") : guestCString(0x100c6730u, "浅瀬"), params);
}

bool ActorWaterDepthSelect::isInDeepWater() const {
    const f32 deep_depth = *mDeepDepth_s;
    if (!(deep_depth > 0.0f))
        return false;
    const void* actor = rawPtr(mActor);
    if (detail::readField<u8>(actor, kIsInWaterOffset) == 0u)
        return false;
    const f32 depth = detail::readField<f32>(actor, kWaterHeightOffset) -
                      actor::actorView(mActor)->getPosition().y;
    return depth > deep_depth;
}

BOTW_EXPORT(0x024bce88, (&constructAiZero<ActorWaterDepthSelect, kAiCtor, 0x100c6778u>));
BOTW_EXPORT(0x024bcf14, &ksys::act::ai::ActionBase::destroyBaseDefault<kAiDtor>);
BOTW_EXPORT(0x024bd014, &ActorWaterDepthSelect::calc_);
BOTW_EXPORT(0x024bd15c, &ActorWaterDepthSelect::loadParams_);
BOTW_EXPORT(0x024bd264, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bd2a0, &aiPostLeave);
BOTW_EXPORT(0x024bd2ac, &ActorWaterDepthSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024bd368, &ActorWaterDepthSelect::isFailed);
BOTW_EXPORT(0x024bd3a4, &ActorWaterDepthSelect::isFinished);
BOTW_EXPORT(0x024bd3e0, &ActorWaterDepthSelect::isChangeable);
BOTW_EXPORT(0x024bcfcc, &ActorWaterDepthSelect::enter_);
BOTW_EXPORT(0x024bcf70, &ActorWaterDepthSelect::isInDeepWater);

} // namespace uking::ai
