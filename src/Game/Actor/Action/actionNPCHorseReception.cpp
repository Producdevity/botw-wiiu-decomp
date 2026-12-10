// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseReception.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCHorseReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d10u, 0x10489d14u, 0x10083794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083774u>>(type);
}

void NPCHorseReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02316510, &NPCHorseReception::enter_);
BOTW_EXPORT(0x023164bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02316944, &NPCHorseReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
