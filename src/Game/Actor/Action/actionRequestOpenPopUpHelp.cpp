// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestOpenPopUpHelp.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool RequestOpenPopUpHelp::oneShot_() {
    if (detail::ptrOf(mHelpType_d) == nullptr) {
        return false;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mHelpType_d), 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02386274u, val_1);
    if (static_cast<s32>(res_2) != -1) {
        botw::abi::call<void>(0x0307359cu, res_2);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x023862a8, &RequestOpenPopUpHelp::oneShot_);
BOTW_EXPORT(0x023868f8, &RequestOpenPopUpHelp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02386220, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023862fc, &RequestOpenPopUpHelp::init_);
BOTW_EXPORT(0x02386304, &RequestOpenPopUpHelp::loadParams_);

BOTW_EXPORT(0x023861b4, &constructAction<RequestOpenPopUpHelp, 0x100953b0u>);

} // namespace uking::action
