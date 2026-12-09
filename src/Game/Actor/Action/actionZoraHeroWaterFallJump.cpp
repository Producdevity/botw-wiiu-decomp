// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionZoraHeroWaterFallJump.h"

namespace uking::action {

void ZoraHeroWaterFallJump::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

bool ZoraHeroWaterFallJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b084u, 0x1048b080u, 0x100be814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be804u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be7f4u>>(type);
}

BOTW_EXPORT(0x0246f90c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246fcf0, &ZoraHeroWaterFallJump::loadParams_);
BOTW_EXPORT(0x0246fe24, &ZoraHeroWaterFallJump::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
