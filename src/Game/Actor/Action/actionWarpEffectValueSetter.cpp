// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpEffectValueSetter.h"

namespace uking::action {

void WarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

bool WarpEffectValueSetter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871c0u, 0x104871c4u, 0x100126dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100126ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100126bcu>>(type);
}

BOTW_EXPORT(0x02093118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020932a8, &WarpEffectValueSetter::loadParams_);
BOTW_EXPORT(0x0209399c, &WarpEffectValueSetter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
