// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToReferenceAnchor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aed4u, 0x1048aed8u, 0x100b99c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b99b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b99a8u>>(type);
}

void WarpPlayerToReferenceAnchor::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;
    auto* mgr = detail::readGlobalPtr<void>(0x10463ee8u);
    if (!mgr) {
        detail::setFailed(this);
        return;
    }
    if (botw::abi::call<u32>(0x02c581dcu, mgr) != 0) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02453260, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024534c4, &WarpPlayerToReferenceAnchor::calc_);
BOTW_EXPORT(0x02453830, &WarpPlayerToReferenceAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
