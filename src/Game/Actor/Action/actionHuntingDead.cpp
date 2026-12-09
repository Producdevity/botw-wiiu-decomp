// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHuntingDead.h"

namespace uking::action {

bool HuntingDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489600u, 0x10489604u, 0x10070828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070808u>>(type);
}

void HuntingDead::leave_() {}

void HuntingDead::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mIsUseOffsetY_s, "IsUseOffsetY");
    getStaticParam(&mOffsetBoneName_s, "OffsetBoneName");
    getStaticParam(&mExtraOffset_s, "ExtraOffset");
}

BOTW_EXPORT(0x022a1ad8, &HuntingDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a1b98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a1b94, &HuntingDead::leave_);
BOTW_EXPORT(0x022a193c, &HuntingDead::loadParams_);

} // namespace uking::action
