// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDashAndAttack.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool DashAndAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b934u, 0x1048b930u, 0x100dee00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dedf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dede0u>>(type);
}

bool DashAndAttack::init_(sead::Heap* heap) { return true; }

void DashAndAttack::calc_() {
    botw::GuestLocal<sead::Vector3f> ctx_vec;
    botw::abi::call<void>(0x0255b994u, this, ctx_vec.ptr());
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();

    botw::GuestLocal<sead::SafeString> search_key(sead::SafeString::fromGuestAddr(0x100dee60u));
    ksys::act::ai::GhsPmf pmf{};
    pmf.delta = 0;
    pmf.index = -1;
    pmf.fn_or_vptr_off = 0x0255c830u;

    ksys::act::ai::ActionBase* cur = child;
    while (cur != nullptr) {
        if (cur->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = cur->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
                botw::abi::call<void>(0x0255cb80u, sub, ctx_vec.ptr(), search_key.ptr(),
                                      pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x0255c830u, &cur->mParams, ctx_vec.ptr(), search_key.ptr());
        if (cur->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild)) {
            break;
        }
        cur = cur->vcallGetCurrentChild();
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        if (aiIsChildChangeable(child)) {
            if (botw::abi::call<u32>(0x0255bb40u, this, ctx_vec.ptr()) != 0u ||
                botw::abi::call<u32>(0x0255c060u, this) != 0u) {
                botw::abi::call<void>(0x0255be78u, this, ctx_vec.ptr());
            }
        }
        return;
    }

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100dee6cu>(""))) {
        aiSetFinished(this);
        return;
    }
    if (botw::abi::call<u32>(0x0255bb40u, this, ctx_vec.ptr()) == 0u) {
        aiSetFailed(this);
        return;
    }
    botw::abi::call<void>(0x0255be78u, this, ctx_vec.ptr());
}

void DashAndAttack::leave_() {}

void DashAndAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackFrame_s, "AttackFrame");
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mTargetSpeedClampMax_s, "TargetSpeedClampMax");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

BOTW_EXPORT(0x0255cd14, &DashAndAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255b938, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255b98c, &DashAndAttack::init_);
BOTW_EXPORT(0x0255c1fc, &DashAndAttack::calc_);
BOTW_EXPORT(0x0255c434, &DashAndAttack::leave_);
BOTW_EXPORT(0x0255c438, &DashAndAttack::loadParams_);

} // namespace uking::ai
