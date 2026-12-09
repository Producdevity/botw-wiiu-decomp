// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CWRotDirSwitch.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487eb0u, 0x10487eb4u, 0x10031688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031668u>>(type);
}

BOTW_EXPORT(0x0215f064, &constructAction<DgnObj_DLC_CWRotDirSwitch, 0x100316a0u>);
BOTW_EXPORT(0x0215f0c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215f220, &DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
