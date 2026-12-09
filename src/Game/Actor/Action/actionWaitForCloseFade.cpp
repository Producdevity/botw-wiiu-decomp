// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForCloseFade.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitForCloseFade::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae0cu, 0x1048ae10u, 0x100b76c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b76b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b76a8u>>(type);
}

bool WaitForCloseFade::init_(sead::Heap* heap) { return true; }

void WaitForCloseFade::enter_(ksys::act::ai::InlineParamPack* params) {}

void WaitForCloseFade::leave_() {}

void WaitForCloseFade::loadParams_() { getDynamicParam(&mOrClosing_d, "OrClosing"); }

BOTW_EXPORT(0x02448d38, &WaitForCloseFade::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024487e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02448834, &WaitForCloseFade::init_);
BOTW_EXPORT(0x0244883c, &WaitForCloseFade::enter_);
BOTW_EXPORT(0x02448918, &WaitForCloseFade::leave_);
BOTW_EXPORT(0x0244891c, &WaitForCloseFade::loadParams_);

BOTW_EXPORT(0x02448774, &constructAction<WaitForCloseFade, 0x100b76ecu>);

} // namespace uking::action
