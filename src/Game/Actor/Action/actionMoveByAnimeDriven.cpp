// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDriven.h"

namespace uking::action {

void MoveByAnimeDriven::loadParams_() {
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

bool MoveByAnimeDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007cf64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007cf44u>>(type);
}

BOTW_EXPORT(0x022fa430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022fac6c, &MoveByAnimeDriven::loadParams_);
BOTW_EXPORT(0x022fae64, &MoveByAnimeDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
