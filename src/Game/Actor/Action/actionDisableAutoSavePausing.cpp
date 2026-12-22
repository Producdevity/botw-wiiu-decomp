// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisableAutoSavePausing.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisableAutoSavePausing::oneShot_() {
    void* save_mgr = detail::readGlobalPtr(0x10467c80u);
    const u16 flags = detail::readField<u16>(save_mgr, 0x1970);
    detail::writeField<u16>(save_mgr, 0x1970, static_cast<u16>(flags & 0xfffbu));
    return true;
}

bool DisableAutoSavePausing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f00u, 0x10487f04u, 0x100323a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032384u>>(type);
}

BOTW_EXPORT(0x02161b60, &constructAction<DisableAutoSavePausing, 0x100323bcu>);
BOTW_EXPORT(0x02161bc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02161c18, &DisableAutoSavePausing::oneShot_);
BOTW_EXPORT(0x02161d24, &DisableAutoSavePausing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
