#include "Game/Actor/AI/aiCapturedActorReaction.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void CapturedActorReaction::calc_() {
    if (static_cast<u8>(mSkipOnce) != 0u) {
        mSkipOnce = 0u;
        return;
    }
    void* dmg = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
    if (!dmg)
        return;

    const s32 attr = virtualCall<s32>(dmg, 0x1cu, 7u);
    const s32 type = virtualCall<s32>(dmg, 0x1cu, 6u);
    if (attr == 34) {
        botw::abi::call<void>(0x02532fb4u, this);
        return;
    }
    if (type == 17) {
        botw::abi::call<void>(0x0253302cu, this);
        return;
    }
    if (attr != -1 &&
        aiIsCurrentChildRaw(this, rodataStr<0x100d7d78u>("\346\255\273\344\272\241"))) {
        botw::abi::call<void>(0x02533234u, this);
    }
}

bool CapturedActorReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b724u, 0x1048b728u, 0x100d7cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7cd8u>>(type);
}

void CapturedActorReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kGetDamageMgr = 0x02b62bc8u;
    constexpr u32 kDamageTypeShock = 0x22;
    constexpr u32 kDamageReactionBlown = 0x11;
    auto* actor = detail::ptrOf(mActor);
    mSkipOnce = 1;
    auto* damage = botw::abi::call<void*>(kGetDamageMgr, actor);
    if (damage == nullptr)
        detail::setFailed(this);
    else if (detail::vcallAt<u32>(damage, 0x1c, 0x44) == kDamageTypeShock)
        botw::abi::call<void>(0x02532fb4u, this);
    else if (detail::vcallAt<u32>(damage, 0x1c, 0x3c) == kDamageReactionBlown)
        botw::abi::call<void>(0x0253302cu, this);
    else
        botw::abi::call<void>(0x025330a4u, this);
}

BOTW_EXPORT(0x02532f58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02533244, &CapturedActorReaction::calc_);
BOTW_EXPORT(0x02533610, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253364c, &aiPostLeave);
BOTW_EXPORT(0x02533658, &CapturedActorReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02533150, &CapturedActorReaction::enter_);

} // namespace uking::ai
