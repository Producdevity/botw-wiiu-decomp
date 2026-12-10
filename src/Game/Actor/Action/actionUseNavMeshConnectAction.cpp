// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionUseNavMeshConnectAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool UseNavMeshConnectAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490148u, 0x10492940u, 0x1029bf7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029bf6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029bf5cu>>(type);
}

void UseNavMeshConnectAction::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    if (val_1 == 0) {
        return;
    }
    botw::GuestCString key_2_cs("NavMeshConnect");
    botw::GuestLocal<sead::SafeString> key_2(key_2_cs.cstr());
    u32 res_3 = botw::abi::call<u32>(0x034bcbbcu, val_1, key_2.ptr());
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x034a9b38u, res_3);
}

BOTW_EXPORT(0x0326f308, &UseNavMeshConnectAction::leave_);
BOTW_EXPORT(0x0326f1ec, &constructAction<UseNavMeshConnectAction, 0x1029bfb4u>);
BOTW_EXPORT(0x0326f250, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326f444, &UseNavMeshConnectAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
