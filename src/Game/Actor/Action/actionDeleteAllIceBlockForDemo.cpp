// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeleteAllIceBlockForDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DeleteAllIceBlockForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dd0u, 0x10487dd4u, 0x1002f1c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f1b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f1a8u>>(type);
}

bool DeleteAllIceBlockForDemo::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10463780u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02a25928u, gval_1);
    return true;
}

BOTW_EXPORT(0x02151cc8, &DeleteAllIceBlockForDemo::oneShot_);
BOTW_EXPORT(0x02151c10, &constructAction<DeleteAllIceBlockForDemo, 0x1002f1e0u>);
BOTW_EXPORT(0x02151c74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02151dec, &DeleteAllIceBlockForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
