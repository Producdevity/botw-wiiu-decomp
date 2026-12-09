// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHornUse.h"

namespace uking::action {

void HornUse::loadParams_() {
    botw::abi::call<void>(0x021958e4u, this); // uking::action::EquipHornUseBase::loadParams_
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSpreadTime_s, "SpreadTime");
    getStaticParam(&mTerrorLevel_s, "TerrorLevel");
    getStaticParam(&mNoticeMaskState_s, "NoticeMaskState");
}

bool HornUse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489418u, 0x1048941cu, 0x1006b8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488284u, 0x10488288u, 0x1006b888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x1006b878u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x1006b868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006b858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b828u>>(type);
}

BOTW_EXPORT(0x0227e5f0, &HornUse::loadParams_);

BOTW_EXPORT(0x0227ea70, &HornUse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
