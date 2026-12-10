// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChuchuPreAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ChuchuPreAttack::loadParams_() {
    botw::abi::call<void>(0x02250f28u, this); // uking::action::GelJumpBase::loadParams_
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mPosReduceRatioByDamage_s, "PosReduceRatioByDamage");
    getStaticParam(&mDamageAS_s, "DamageAS");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
    getStaticParam(&mDamageSubAS_s, "DamageSubAS");
}

bool ChuchuPreAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cb4u, 0x10487cb0u, 0x1002c474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487cacu, 0x10487ca8u, 0x1002c43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c41cu>>(type);
}

bool ChuchuPreAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022502a8u, this, heap);
}

void ChuchuPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022502b0u, this);
    detail::writeField<u8>(this, 0xe4, static_cast<u8>(0u));
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0xcc));
    botw::abi::call<void>(0x02144ea4u, this, 1u);
}

void ChuchuPreAttack::leave_() {
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xcc));
    botw::abi::call<void>(0x02145408u, this);
    botw::abi::call<void>(0x02250e7cu, this);
}

BOTW_EXPORT(0x02144f70, &ChuchuPreAttack::enter_);
BOTW_EXPORT(0x02145480, &ChuchuPreAttack::leave_);
BOTW_EXPORT(0x02144ea0, &ChuchuPreAttack::init_);
BOTW_EXPORT(0x021454c4, &ChuchuPreAttack::loadParams_);

BOTW_EXPORT(0x02145a3c, &ChuchuPreAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
