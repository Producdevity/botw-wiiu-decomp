// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoriblinSpearBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

bool isCurrentChildGuest(const ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

void updateChildTargetPos(const ksys::act::ai::Ai* self, sead::Vector3f* target_pos) {
    auto* child = self->vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10129388u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x0276c090u;
    child->setDynamicParamImpl<0x0276c3e8u>(target_pos, key.ptr(), pmf.ptr());
}

} // namespace

void MoriblinSpearBattle::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (isCurrentChildGuest(this, 0x10129370u) || isCurrentChildGuest(this, 0x1012937cu) ||
            isCurrentChildGuest(this, 0x10129360u)) {
            botw::abi::call<void>(0x0276ac54u, this);
            return;
        }
        if (isCurrentChildGuest(this, 0x10129358u) && aiIsChildFailed(vcallGetCurrentChild())) {
            aiSetFailed(this);
            return;
        }
    }

    if (isCurrentChildGuest(this, 0x10129358u)) {
        botw::abi::call<void>(0x0276ad28u, this);
        updateChildTargetPos(this, rawPtr(mTargetPos_d));
        if (!aiIsChildChangeable(vcallGetCurrentChild()))
            return;
        if (botw::abi::call<u32>(0x0276af10u, this) != 0u) {
            botw::abi::call<void>(0x0276a8b0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x0276b060u, this) != 0u) {
            botw::abi::call<void>(0x0276b0b8u, this);
            return;
        }
        if (botw::abi::call<u32>(0x0276b294u, this) != 0u) {
            botw::abi::call<void>(0x0276b39cu, this);
            return;
        }
        if (botw::abi::call<u32>(0x0276b470u, this) != 0u)
            aiSetFailed(this);
        return;
    }

    if (isCurrentChildGuest(this, 0x10129370u)) {
        updateChildTargetPos(this, rawPtr(mTargetPos_d));
        return;
    }

    if (isCurrentChildGuest(this, 0x1012937cu)) {
        botw::abi::call<void>(0x0276ad28u, this);
        updateChildTargetPos(this, rawPtr(mTargetPos_d));
        if (!aiIsChildChangeable(vcallGetCurrentChild()))
            return;
        if (botw::abi::call<u32>(0x0276b490u, this) == 0u) {
            botw::abi::call<void>(0x0276ab60u, this);
            return;
        }
        if (botw::abi::call<u32>(0x0276b470u, this) != 0u)
            aiSetFailed(this);
    }
}

void MoriblinSpearBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mForceAttackDist_s, "ForceAttackDist");
}

bool MoriblinSpearBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool MoriblinSpearBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccc8u, 0x1048ccc4u, 0x10129288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129240u>>(type);
}

BOTW_EXPORT(0x0276b58c, &MoriblinSpearBattle::calc_);
BOTW_EXPORT(0x0276bbd8, &MoriblinSpearBattle::loadParams_);

BOTW_EXPORT(0x0276a778, &MoriblinSpearBattle::isChangeable);
BOTW_EXPORT(0x0276c57c, &MoriblinSpearBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
