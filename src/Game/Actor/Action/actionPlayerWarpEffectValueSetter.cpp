// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerWarpEffectValueSetter.h"

namespace uking::action {

void PlayerWarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

bool PlayerWarpEffectValueSetter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0e4u, 0x1048a0e8u, 0x1008f1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f1a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f194u>>(type);
}

BOTW_EXPORT(0x0235fe6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02360068, &PlayerWarpEffectValueSetter::loadParams_);
BOTW_EXPORT(0x02360944, &PlayerWarpEffectValueSetter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
