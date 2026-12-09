// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetMaterialVisible.h"

namespace uking::action {

bool SetMaterialVisible::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a524u, 0x1048a528u, 0x1009bc48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bc38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bc28u>>(type);
}

bool SetMaterialVisible::init_(sead::Heap* heap) { return true; }

void SetMaterialVisible::loadParams_() {
    getStaticParam(&mIsVisible_s, "IsVisible");
    getDynamicParam(&mMaterialName_d, "MaterialName");
}

BOTW_EXPORT(0x023a7a78, &SetMaterialVisible::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a752c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a7650, &SetMaterialVisible::init_);
BOTW_EXPORT(0x023a7658, &SetMaterialVisible::loadParams_);

} // namespace uking::action
