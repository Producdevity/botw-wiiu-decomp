// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForCloseFade.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

void* getFadeScreen() {
    void* ui_mgr = detail::readGlobalPtr(0x1047e650u);
    const u32 count = detail::readField<u32>(ui_mgr, 0x14);
    void* screens = detail::readPtr(ui_mgr, 0x18);
    return detail::readPtr(screens, count > 0x4eu ? static_cast<s32>(0x4eu * 4u) : 0);
}

} // namespace

bool WaitForCloseFade::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae0cu, 0x1048ae10u, 0x100b76c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b76b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b76a8u>>(type);
}

bool WaitForCloseFade::init_(sead::Heap* heap) { return true; }

void WaitForCloseFade::enter_(ksys::act::ai::InlineParamPack* params) {}

void WaitForCloseFade::calc_() {
    if (detail::vcallAt<bool>(this, 0x0c, 0x2c) || detail::vcallAt<bool>(this, 0x0c, 0x24))
        return;

    if (detail::readBool(*detail::ptrOf(mOrClosing_d))) {
        if (botw::abi::call<bool>(0x03a3e8e8u, getFadeScreen()))
            detail::setFinished(this);
    }

    if (botw::abi::call<bool>(0x03a3e4dcu, getFadeScreen()))
        detail::setFinished(this);
}

void WaitForCloseFade::leave_() {}

void WaitForCloseFade::loadParams_() { getDynamicParam(&mOrClosing_d, "OrClosing"); }

BOTW_EXPORT(0x02448d38, &WaitForCloseFade::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024487e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02448834, &WaitForCloseFade::init_);
BOTW_EXPORT(0x0244883c, &WaitForCloseFade::enter_);
BOTW_EXPORT(0x02448840, &WaitForCloseFade::calc_);
BOTW_EXPORT(0x02448918, &WaitForCloseFade::leave_);
BOTW_EXPORT(0x0244891c, &WaitForCloseFade::loadParams_);

BOTW_EXPORT(0x02448774, &constructAction<WaitForCloseFade, 0x100b76ecu>);

} // namespace uking::action
