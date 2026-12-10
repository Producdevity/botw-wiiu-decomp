// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestCreateHCIModel.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RequestCreateHCIModel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2d8u, 0x1048a2dcu, 0x10094ae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094ac4u>>(type);
}

bool RequestCreateHCIModel::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x104698c8u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02e8cd28u, gval_1);
    return true;
}

BOTW_EXPORT(0x0238432c, &RequestCreateHCIModel::oneShot_);
BOTW_EXPORT(0x02384274, &constructAction<RequestCreateHCIModel, 0x10094afcu>);
BOTW_EXPORT(0x023842d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023844d4, &RequestCreateHCIModel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
