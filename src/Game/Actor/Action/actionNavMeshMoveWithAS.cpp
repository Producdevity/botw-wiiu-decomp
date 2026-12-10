// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshMoveWithAS.h"

namespace uking::action {

bool NavMeshMoveWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bf0u, 0x10489bf4u, 0x10080138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x10080128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10080118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100800f8u>>(type);
}

void NavMeshMoveWithAS::loadParams_() {
    botw::abi::call<void>(0x02306df8u, this);
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02307ebc, &NavMeshMoveWithAS::loadParams_);
BOTW_EXPORT(0x02308050, &NavMeshMoveWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
