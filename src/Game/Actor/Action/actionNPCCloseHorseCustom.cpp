// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCCloseHorseCustom.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCCloseHorseCustom::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cb8u, 0x10489cbcu, 0x10082474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082454u>>(type);
}

void NPCCloseHorseCustom::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03076cc4u, this, params);
}

BOTW_EXPORT(0x0230ffa4, &NPCCloseHorseCustom::enter_);
BOTW_EXPORT(0x0230fee4, &constructAction<NPCCloseHorseCustom, 0x10082498u>);
BOTW_EXPORT(0x0230ff48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02310330, &NPCCloseHorseCustom::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
