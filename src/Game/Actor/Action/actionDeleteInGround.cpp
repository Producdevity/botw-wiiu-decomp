// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeleteInGround.h"

namespace uking::action {

void DeleteInGround::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

bool DeleteInGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dd8u, 0x10487ddcu, 0x1002f300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f2e0u>>(type);
}

BOTW_EXPORT(0x02151f3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021522cc, &DeleteInGround::loadParams_);
BOTW_EXPORT(0x02152400, &DeleteInGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
