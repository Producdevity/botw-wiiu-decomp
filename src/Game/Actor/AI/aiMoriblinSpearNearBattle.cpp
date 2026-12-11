// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoriblinSpearNearBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool MoriblinSpearNearBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccccu, 0x1048ccd0u, 0x1012954cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012953cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012952cu>>(type);
}

void MoriblinSpearNearBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    bool hasChild = botw::abi::call<u32>(0x030e9a80u, this, 0) != 0;
    if (!hasChild)
        hasChild = botw::abi::call<u32>(0x030e9a80u, this, 4) != 0;
    if (hasChild && botw::abi::call<u32>(0x0276c790u, this) != 0) {
        botw::abi::call<void>(0x0276c9e8u, this);
        return;
    }

    void* rng = rawPtr(botw::global_at<gptr<void>, 0x1046c948u>());
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const s32 roll = static_cast<s32>((static_cast<u64>(r) * 100ull) >> 32);
    const s32 walkPer = static_cast<s32>(*rawPtr(mBackWalkPer_s));
    if (roll < walkPer) {
        botw::abi::call<void>(0x0276c9e8u, this);
        return;
    }
    if (roll < walkPer + static_cast<s32>(*rawPtr(mBackStepPer_s)))
        botw::abi::call<void>(0x0276caacu, this);
    else
        botw::abi::call<void>(0x0276cb9cu, this);
}

void MoriblinSpearNearBattle::leave_() {}

void MoriblinSpearNearBattle::loadParams_() {
    getStaticParam(&mBackWalkPer_s, "BackWalkPer");
    getStaticParam(&mBackStepPer_s, "BackStepPer");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool MoriblinSpearNearBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0276d790, &MoriblinSpearNearBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276d84c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276cc60, &MoriblinSpearNearBattle::enter_);
BOTW_EXPORT(0x0276d8a0, &MoriblinSpearNearBattle::leave_);
BOTW_EXPORT(0x0276d034, &MoriblinSpearNearBattle::loadParams_);

BOTW_EXPORT(0x0276c754, &MoriblinSpearNearBattle::isChangeable);

} // namespace uking::ai
