#include "Game/Actor/AI/aiReuseBulletPartsRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

ReuseBulletPartsRoot* ReuseBulletPartsRoot::construct(ReuseBulletPartsRoot* self,
                                                      const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<ReuseBulletPartsRoot*>(kOperatorNew, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014b1e4u);

    fieldAt<be<u32>>(self, 0x40u) = 0x1014b174u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x20u);
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0u;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    fieldAt<u8>(self, 0x3cu) = 0u;

    fieldAt<be<u32>>(self, 0x40u) = 0x101ad7c0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x44u);
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<u8>(self, 0x54u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool ReuseBulletPartsRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c278u, 0x1048c27cu, 0x1014b154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b134u>>(type);
}

void ReuseBulletPartsRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr u32 kCanReuse = 2;
    auto* actor = actor::actorView(mActor);
    mIsFinished = false;
    if (detail::readField<u32>(detail::readPtr(actor, 0x390), 0xac) != kCanReuse) {
        botw::abi::call<void>(0x02874c78u, this);
        return;
    }
    actor->mFlags = actor->mFlags | 0x2000u;
    if (auto* chemical = detail::readPtr(actor::actorView(mActor), 0x3b0)) {
        detail::writeField<u32>(chemical, 0x10, detail::readField<u32>(chemical, 0x10) | 0x40u);
    }
    botw::abi::call<void>(0x02874c68u, this);
}

BOTW_EXPORT(0x02874a64, &ReuseBulletPartsRoot::construct);
BOTW_EXPORT(0x02875228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02875264, &aiPostLeave);
BOTW_EXPORT(0x02875274, &ReuseBulletPartsRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02874c88, &ReuseBulletPartsRoot::enter_);

} // namespace uking::ai
