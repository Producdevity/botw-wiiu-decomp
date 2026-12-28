#include "Game/Actor/AI/aiGanonWeaponAttackOnFloor.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GanonWeaponAttackOnFloor::calc_() {
    botw::GuestLocal<sead::SafeString> target_pos_key(sead::SafeString::fromGuestAddr(0x100ff770u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0264c168u;
    vcallGetCurrentChild()->setDynamicParamImpl<0x0264c4acu>(rawPtr(mTargetPos_d),
                                                             target_pos_key.ptr(), setter.ptr());

    botw::GuestLocal<sead::SafeString> next_pos_key(sead::SafeString::fromGuestAddr(0x100ff77cu));
    vcallGetCurrentChild()->setDynamicParamImpl<0x0264c4acu>(rawPtr(mTargetPos_d),
                                                             next_pos_key.ptr(), setter.ptr());

    botw::GuestLocal<sead::SafeString> attack_child_key(
        sead::SafeString::fromGuestAddr(0x100ff768u));
    if (!botw::abi::call<bool>(kAiIsCurrentChild, this, attack_child_key.ptr()))
        return;

    if (aiIsChildFinished(vcallGetCurrentChild())) {
        botw::abi::call<void>(0x0264b91cu, this);
        return;
    }

    if (aiIsChildFailed(vcallGetCurrentChild())) {
        setFailed();
        return;
    }

    using GanonActorType = sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x100ff6f0u>;
    auto* ganon = dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u);
    if (ganon != nullptr) {
        botw::abi::call<void>(0x0379241cu, &mTimer,
                              static_cast<f32>(botw::global_at<be<f32>, 0x100ff760u>()));
        if (botw::abi::call<bool>(0x02476910u, ganon,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100ff764u>()))) {
            const s32 counter = static_cast<s32>(fieldAt<be<s32>>(ganon, 0xee4u));
            if (counter >= 3 || static_cast<f32>(mTimer) <
                                    static_cast<f32>(botw::global_at<be<f32>, 0x100ff700u>())) {
                fieldAt<be<s32>>(ganon, 0xee4u) = 0;
                setFailed();
            }
        }
    }
}

bool GanonWeaponAttackOnFloor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c198u, 0x1048c19cu, 0x100ff6a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ff680u>>(type);
}

void GanonWeaponAttackOnFloor::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0264b9c4, &GanonWeaponAttackOnFloor::calc_);
BOTW_EXPORT(0x0264bd58, &GanonWeaponAttackOnFloor::loadParams_);
BOTW_EXPORT(0x0264b5f8, (&constructAiZero<GanonWeaponAttackOnFloor, kAiCtor, 0x100ff7bcu>));
BOTW_EXPORT(0x0264b690, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0264c5f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264c634, &aiPostLeave);
BOTW_EXPORT(0x0264c640, &GanonWeaponAttackOnFloor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
