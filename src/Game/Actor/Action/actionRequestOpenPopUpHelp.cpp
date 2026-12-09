// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestOpenPopUpHelp.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RequestOpenPopUpHelp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2f0u, 0x1048a2f4u, 0x10095380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095360u>>(type);
}

bool RequestOpenPopUpHelp::init_(sead::Heap* heap) { return true; }

void RequestOpenPopUpHelp::loadParams_() { getDynamicParam(&mHelpType_d, "HelpType"); }

BOTW_EXPORT(0x023868f8, &RequestOpenPopUpHelp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02386220, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023862fc, &RequestOpenPopUpHelp::init_);
BOTW_EXPORT(0x02386304, &RequestOpenPopUpHelp::loadParams_);

BOTW_EXPORT(0x023861b4, &constructAction<RequestOpenPopUpHelp, 0x100953b0u>);

} // namespace uking::action
