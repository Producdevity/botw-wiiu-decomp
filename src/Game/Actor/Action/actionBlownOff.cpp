// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBlownOff.h"
#include <algorithm>
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BlownOff::destroy(BlownOff* self, u32 flags) {
    if (!self)
        return;

    void* cb = detail::readPtr(self, 0xc0);
    detail::writeField<u32>(self, 0xc8, 0x100265f0u);
    if (cb != nullptr)
        detail::vcallAt<void>(cb, 0x1c, 0x64, detail::fieldPtr(self, 0xb8));

    botw::abi::call<void>(0x0236ac44u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

void BlownOff::loadParams_() {
    getStaticParam(&mAddTime_s, "AddTime");
    getStaticParam(&mLifeReflexRatio_s, "LifeReflexRatio");
    getStaticParam(&mImpulseRatio_s, "ImpulseRatio");
    botw::abi::call<void>(0x0236c0a4u, this); // uking::action::Ragdoll::loadParams_
}

bool BlownOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10026618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100265e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100265c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100265b0u>>(type);
}

bool BlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0236adf8u, this, heap);
}

void BlownOff::leave_() {
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xb8));
    botw::abi::call<void>(0x0236bf90u, this);
}

bool BlownOff::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x8c);
    return (((val_1 ^ 1u) == 0 ? 1u : 0u)) != 0;
}

void BlownOff::calc_() {
    constexpr actor::RuntimeType kActorType{0x10485ce0u, 0x10485ce4u, 0x10026628u};
    constexpr s32 kGetDamageInfo = 0x44;
    constexpr u32 kStateBlown = 1;
    auto* actor = actor::dynamicCast<actor::ActorView, kActorType>(detail::ptrOf(mActor));
    if (actor == nullptr || botw::abi::call<void*>(0x037966a8u, actor) == nullptr)
        return;
    if (mIsStarted != 0u) {
        mIsStarted = 0;
    } else if (auto* damage_mgr = botw::abi::call<void*>(0x02b62bc8u, actor)) {
        const auto* damage = detail::vcallAt<void*>(damage_mgr, 0x1c, kGetDamageInfo);
        if (botw::abi::call<u32>(0x02b72674u, damage) != 0u) {
            if (mBlownState == kStateBlown) {
                mRemainingTime =
                    actor::toInt(std::min(static_cast<f32>(static_cast<s32>(mRemainingTime)),
                                          static_cast<f32>(actor::toInt(mElapsedTime))));
            }
            botw::abi::call<void>(0x0236b0dcu, this);
        }
    }
    botw::abi::call<void>(0x0236b7f8u, this);
}

BOTW_EXPORT(0x0211bb00, &BlownOff::destroy);
BOTW_EXPORT(0x0211bedc, &BlownOff::leave_);
BOTW_EXPORT(0x0211c510, &BlownOff::isChangeable);
BOTW_EXPORT(0x0211bb9c, &BlownOff::init_);
BOTW_EXPORT(0x0211bf18, &BlownOff::loadParams_);

BOTW_EXPORT(0x0211c414, &BlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211bd70, &BlownOff::calc_);

} // namespace uking::action
