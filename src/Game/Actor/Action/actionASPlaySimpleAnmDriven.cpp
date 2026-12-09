// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionASPlaySimpleAnmDriven.h"

namespace uking::action {

void ASPlaySimpleAnmDriven::loadParams_() {
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mResetTransBoneOnLeave_s, "ResetTransBoneOnLeave");
    getStaticParam(&mASName_s, "ASName");
}

bool ASPlaySimpleAnmDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487700u, 0x10487704u, 0x1001da00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d9f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d9e0u>>(type);
}

BOTW_EXPORT(0x020ed12c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020ed640, &ASPlaySimpleAnmDriven::loadParams_);
BOTW_EXPORT(0x020ed9bc, &ASPlaySimpleAnmDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
