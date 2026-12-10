// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseWaitAndLookAtNPC.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseWaitAndLookAtNPC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895b8u, 0x104895bcu, 0x1006fd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x1006fd28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fd18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fd08u>>(type);
}

bool HorseWaitAndLookAtNPC::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}
void HorseWaitAndLookAtNPC::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032d3660u, this, params);
    if (auto* flags = detail::vcallAt<be<u32>*>(detail::ptrOf(mActor), 0xe8, 0x41c))
        *flags = static_cast<u32>(*flags) | 0x00200000u;
}
void HorseWaitAndLookAtNPC::leave_() {
    botw::abi::call<void>(0x032d44a4u, this);
    if (auto* flags = detail::vcallAt<be<u32>*>(detail::ptrOf(mActor), 0xe8, 0x41c))
        *flags = static_cast<u32>(*flags) & ~0x00200000u;
}
void HorseWaitAndLookAtNPC::loadParams_() { botw::abi::tail_call<void>(0x032d44e0u, this); }

BOTW_EXPORT(0x0229eb08, &HorseWaitAndLookAtNPC::init_);
BOTW_EXPORT(0x0229eb0c, &HorseWaitAndLookAtNPC::enter_);
BOTW_EXPORT(0x0229ed54, &HorseWaitAndLookAtNPC::leave_);
BOTW_EXPORT(0x0229edb0, &HorseWaitAndLookAtNPC::loadParams_);
BOTW_EXPORT(0x0229eab4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x0229ee88, &HorseWaitAndLookAtNPC::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229ea50,
            &constructActionWithPad<HorseWaitAndLookAtNPC, 0x1006fd70u, 0x032d3558u, 0x24u>);

} // namespace uking::action
