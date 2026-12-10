// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCCalculateMaterialValue.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCCalculateMaterialValue::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ca0u, 0x10489ca4u, 0x10082034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082014u>>(type);
}

bool NPCCalculateMaterialValue::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10469978u);
    auto* gval_2 = detail::readGlobalPtr(0x1046d5b0u);
    u32 res_3 = botw::abi::call<u32>(0x02eb8cc0u, gval_1);
    botw::GuestCString key_4_cs("AllMaterialValue");
    botw::GuestLocal<sead::SafeString> key_4(key_4_cs.cstr());
    u32 res_5 = botw::abi::call<u32>(0x0320400cu, gval_2, res_3, key_4.ptr());
    return (res_5) != 0;
}

BOTW_EXPORT(0x0230ec00, &NPCCalculateMaterialValue::oneShot_);
BOTW_EXPORT(0x0230eb48, &constructAction<NPCCalculateMaterialValue, 0x1008206cu>);
BOTW_EXPORT(0x0230ebac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230ef24, &NPCCalculateMaterialValue::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
