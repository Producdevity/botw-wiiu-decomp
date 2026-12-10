// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseReceptionRelease.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d18u, 0x10489d1cu, 0x100838ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100838dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100838ccu>>(type);
}

void NPCHorseReceptionRelease::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02316ac0, &NPCHorseReceptionRelease::enter_);
BOTW_EXPORT(0x02316a6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02316ef4, &NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
