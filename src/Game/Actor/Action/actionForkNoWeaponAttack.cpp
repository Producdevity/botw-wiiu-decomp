// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkNoWeaponAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c98u, 0x10488c9cu, 0x10056c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10056c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10056c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056c68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056c58u>>(type);
}

bool ForkNoWeaponAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221776cu, this, heap);
}
void ForkNoWeaponAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02217774u, this, params);
}

void ForkNoWeaponAttack::loadParams_() {
    botw::abi::call<void>(0x022177b4u, this);
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mSeqBank_s, "SeqBank");
}

void ForkNoWeaponAttack::leave_() {
    botw::abi::call<void>(0x02217c54u, this);
    botw::abi::call<void>(0x022177b0u, this);
}

BOTW_EXPORT(0x022169d8, &ForkNoWeaponAttack::leave_);
BOTW_EXPORT(0x02216a0c, &ForkNoWeaponAttack::loadParams_);
BOTW_EXPORT(0x022168e0, &ForkNoWeaponAttack::init_);
BOTW_EXPORT(0x022168e4, &ForkNoWeaponAttack::enter_);
BOTW_EXPORT(0x0221688c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022176f0u>);
BOTW_EXPORT(0x02216d54, &ForkNoWeaponAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0221681c,
            &constructActionWithPad<ForkNoWeaponAttack, 0x10056d2cu, 0x02217618u, 0x48u>);

} // namespace uking::action
