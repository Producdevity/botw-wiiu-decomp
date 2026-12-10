// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSwarmAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkSwarmAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e38u, 0x10488e3cu, 0x1005a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a728u>>(type);
}

bool ForkSwarmAttack::init_(sead::Heap* heap) { return true; }

void ForkSwarmAttack::loadParams_() {
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsAttackOnce_s, "IsAttackOnce");
}

void ForkSwarmAttack::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104879bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x104879bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104879c8u, static_cast<u32>(0x1005a798u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02b60288u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x02224f74, &ForkSwarmAttack::leave_);
BOTW_EXPORT(0x02225334, &ForkSwarmAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02224c90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02224ce4, &ForkSwarmAttack::init_);
BOTW_EXPORT(0x02224ff8, &ForkSwarmAttack::loadParams_);

} // namespace uking::action
