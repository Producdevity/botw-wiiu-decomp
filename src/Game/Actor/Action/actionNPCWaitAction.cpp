// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCWaitAction::loadParams_() {
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

bool NPCWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dc0u, 0x10489dc4u, 0x102b1374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b1364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b1354u>>(type);
}

void NPCWaitAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        return;
    }
    detail::setFailed(this);
}

void NPCWaitAction::leave_() {
    if (auto* animal = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c))
        botw::abi::call<void>(0x03467dd8u, animal);
}

BOTW_EXPORT(0x03328fa4, &NPCWaitAction::calc_);
BOTW_EXPORT(0x03329004, &NPCWaitAction::leave_);
BOTW_EXPORT(0x03329040, &NPCWaitAction::loadParams_);
BOTW_EXPORT(0x033291b0, &NPCWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03329274, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
