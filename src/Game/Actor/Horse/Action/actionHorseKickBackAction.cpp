// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseKickBackAction.h"

namespace uking::action {

void HorseKickBackAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mASName_s, "ASName");
}

bool HorseKickBackAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdccu, 0x10492cdcu, 0x102a7d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7d28u>>(type);
}

BOTW_EXPORT(0x032c8544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c8858, &HorseKickBackAction::loadParams_);
BOTW_EXPORT(0x032c89ac, &HorseKickBackAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
