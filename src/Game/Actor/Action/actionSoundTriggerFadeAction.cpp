// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundTriggerFadeAction.h"

namespace uking::action {

void SoundTriggerFadeAction::loadParams_() { getDynamicParam(&mSound_d, "Sound"); }

bool SoundTriggerFadeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490128u, 0x10492934u, 0x1029b738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b718u>>(type);
}

BOTW_EXPORT(0x0326c3f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326c608, &SoundTriggerFadeAction::loadParams_);
BOTW_EXPORT(0x0326d0e4, &SoundTriggerFadeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
