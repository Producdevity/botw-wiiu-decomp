// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkEvent.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WolfLinkEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* wolf = detail::readGlobalPtr(0x10463830u);
    if (!wolf) {
        detail::setFailed(this);
        return;
    }
    switch (static_cast<u32>(*mAction_d)) {
    case 0:
    case 2:
    case 3:
        detail::setFinished(this);
        return;
    case 1:
        if (botw::abi::call<u32>(0x02a3fe10u, wolf, 1u) != 0) {
            detail::setFinished(this);
            return;
        }
        detail::setFailed(this);
        return;
    default:
        detail::setFailed(this);
        return;
    }
}

void WolfLinkEvent::loadParams_() { getDynamicParam(&mAction_d, "Action"); }

bool WolfLinkEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b098u, 0x1048b09cu, 0x100becb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100beca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bec90u>>(type);
}

BOTW_EXPORT(0x02473b70, &constructAction<WolfLinkEvent, 0x100becd0u>);
BOTW_EXPORT(0x02473bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02473c38, &WolfLinkEvent::enter_);
BOTW_EXPORT(0x02473cd4, &WolfLinkEvent::loadParams_);
BOTW_EXPORT(0x024740f0, &WolfLinkEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
