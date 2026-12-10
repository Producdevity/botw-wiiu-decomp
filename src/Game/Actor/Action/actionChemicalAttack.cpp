// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ChemicalAttack::loadParams_() {
    botw::abi::call<void>(0x02182104u, this); // uking::action::EmitAttackBase::loadParams_
    getStaticParam(&mIsUseMyRange_s, "IsUseMyRange");
    getStaticParam(&mAttackType_s, "AttackType");
}

bool ChemicalAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1002b3ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1002b3bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b39cu>>(type);
}

bool ChemicalAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02181b3cu, this, heap);
}

void ChemicalAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02181b44u, this);
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x031983c8u, res_1, 1u);
}

void ChemicalAttack::leave_() {
    botw::abi::call<void>(0x021820c8u, this);
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x031983c8u, res_1, 0u);
}

BOTW_EXPORT(0x0213ee8c, &ChemicalAttack::enter_);
BOTW_EXPORT(0x0213ef70, &ChemicalAttack::leave_);
BOTW_EXPORT(0x0213ee88, &ChemicalAttack::init_);
BOTW_EXPORT(0x0213efc0, &ChemicalAttack::loadParams_);

BOTW_EXPORT(0x0213ee34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02181ae8u>);
BOTW_EXPORT(0x0213f28c, &ChemicalAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0213edc4, &constructActionWithPad<ChemicalAttack, 0x1002b404u, 0x021819e8u, 0x40u>);

} // namespace uking::action
