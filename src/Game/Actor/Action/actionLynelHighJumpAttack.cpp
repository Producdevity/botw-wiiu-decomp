// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelHighJumpAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct LynelJumpPhysView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mHasGravity08{};
    BOTW_PAD(0x0c, 0x10);
    be<f32> mGravity1c{};
    BOTW_PAD(0x20, 0x28);
    be<u8> mFlags48{};
};
BOTW_CHECK_OFFSET(LynelJumpPhysView, mHasGravity08, 0x08);
BOTW_CHECK_OFFSET(LynelJumpPhysView, mGravity1c, 0x1c);
BOTW_CHECK_OFFSET(LynelJumpPhysView, mFlags48, 0x48);

struct LynelJumpActorView {
    BOTW_PAD(0x00, 0xc28);
    gptr<LynelJumpPhysView> mPhysC28{};
};
BOTW_CHECK_OFFSET(LynelJumpActorView, mPhysC28, 0xc28);

} // namespace

void LynelHighJumpAttack::destroy(LynelHighJumpAttack* self, u32 flags) {
    if (!self)
        return;

    void* cb = detail::readPtr(self, 0x38);
    detail::writeField<u32>(self, 0x40, 0x1007ae48u);
    if (cb != nullptr)
        detail::vcallAt<void>(cb, 0x1c, 0x64, detail::fieldPtr(self, 0x30));

    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

void LynelHighJumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mSavedGravity68 = 1.0f;
    if (auto* lynel = dynamicCastActor<LynelJumpActorView, 0x104867bcu, 0x104867b8u, 0x1007aec0u>(
            detail::ptrOf(mActor))) {
        if (auto* phys = detail::ptrOf(lynel->mPhysC28)) {
            if (static_cast<u32>(phys->mHasGravity08) != 0) {
                mSavedGravity68 =
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(phys->mGravity1c)));
            } else {
                mSavedGravity68 = 0.0f;
            }
            phys->mGravity1c = 0.4000000059604645f;
            phys->mFlags48 = static_cast<u8>(static_cast<u8>(phys->mFlags48) | 0x10u);
        }
    }
    botw::abi::call<void>(0x022baab8u, this, params);
}

void LynelHighJumpAttack::leave_() {
    if (auto* lynel = dynamicCastActor<LynelJumpActorView, 0x104867bcu, 0x104867b8u, 0x1007aec0u>(
            detail::ptrOf(mActor))) {
        if (auto* phys = detail::ptrOf(lynel->mPhysC28)) {
            const f32 saved = static_cast<f32>(mSavedGravity68);
            const f32 cur = (static_cast<u32>(phys->mHasGravity08) != 0)
                                ? static_cast<f32>(phys->mGravity1c)
                                : 0.0f;
            if (saved != cur) {
                phys->mGravity1c = static_cast<f32>(static_cast<f64>(saved));
                phys->mFlags48 = static_cast<u8>(static_cast<u8>(phys->mFlags48) | 0x10u);
            }
        }
    }
    botw::abi::call<void>(0x022bbcf0u, this);
}

bool LynelHighJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899f4u, 0x104899f8u, 0x1007ae80u>,
        sead::RuntimeTypeInfo::TypeNode<0x104897e0u, 0x104897dcu, 0x1007ae70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ae38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007ae28u>>(type);
}

void LynelHighJumpAttack::calc_() { botw::abi::tail_call<void>(0x022bb624u, this); }
void LynelHighJumpAttack::loadParams_() { botw::abi::tail_call<void>(0x022bbd78u, this); }

BOTW_EXPORT(0x022ecd0c, &LynelHighJumpAttack::destroy);
BOTW_EXPORT(0x022ecda4, &LynelHighJumpAttack::enter_);
BOTW_EXPORT(0x022eceb4, &LynelHighJumpAttack::calc_);
BOTW_EXPORT(0x022eceb8, &LynelHighJumpAttack::leave_);
BOTW_EXPORT(0x022ecfa4, &LynelHighJumpAttack::loadParams_);
BOTW_EXPORT(0x022ed3cc, &LynelHighJumpAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
