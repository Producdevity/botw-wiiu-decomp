// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHover.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmDrivenHover::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487548u, 0x1048754cu, 0x100193f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487540u, 0x10487544u, 0x100193e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100193d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100193c4u>>(type);
}

bool AnmDrivenHover::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020cf5ecu, this, heap);
}
void AnmDrivenHover::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020cf5f4u, this, params);
}
void AnmDrivenHover::leave_() { botw::abi::tail_call<void>(0x020cf9d4u, this); }

void AnmDrivenHover::loadParams_() {
    botw::abi::call<void>(0x020cfa10u, this);
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

void AnmDrivenHover::calc_() {
    botw::abi::call<void>(0x020cf6c4u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mRotReduceRatio_s), 0x0);
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), fval_1);
}

BOTW_EXPORT(0x020cf23c, &AnmDrivenHover::calc_);
BOTW_EXPORT(0x020cf27c, &AnmDrivenHover::loadParams_);
BOTW_EXPORT(0x020cf234, &AnmDrivenHover::init_);
BOTW_EXPORT(0x020cf238, &AnmDrivenHover::enter_);
BOTW_EXPORT(0x020cf278, &AnmDrivenHover::leave_);
BOTW_EXPORT(0x020cf1e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cf58cu>);
BOTW_EXPORT(0x020cf3c4, &AnmDrivenHover::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020cf174, &constructActionWithPad<AnmDrivenHover, 0x1001941cu, 0x020cf4c0u, 0x1cu>);

} // namespace uking::action
