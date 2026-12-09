// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumKorokNuts.h"

namespace uking::action {

void IncreaseNumKorokNuts::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumKorokNuts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489678u, 0x1048967cu, 0x10071ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071e98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071e88u>>(type);
}

BOTW_EXPORT(0x022a9020, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a9168, &IncreaseNumKorokNuts::loadParams_);
BOTW_EXPORT(0x022a9774, &IncreaseNumKorokNuts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
