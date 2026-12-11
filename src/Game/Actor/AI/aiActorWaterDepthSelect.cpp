// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorWaterDepthSelect.h"

#include <cstring>

namespace uking::ai {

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

    const bool isDeep = botw::abi::call<bool>(0x024bcf70u, this);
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

} // namespace uking::ai
