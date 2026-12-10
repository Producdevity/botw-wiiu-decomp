// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateActorInAreaBasic.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void CreateActorInAreaBasic::loadParams_() {
    getStaticParam(&mCreateBasePosNum_s, "CreateBasePosNum");
    getStaticParam(&mCreateNewActorIntervalFirst_s, "CreateNewActorIntervalFirst");
    getStaticParam(&mCreateNewActorInterval_s, "CreateNewActorInterval");
    getStaticParam(&mCreateContinueTime_s, "CreateContinueTime");
    getStaticParam(&mAfterWaitTime_s, "AfterWaitTime");
    getStaticParam(&mIsAllowCreateNoSafeArea_s, "IsAllowCreateNoSafeArea");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mBaseOffset_s, "BaseOffset");
    getStaticParam(&mCreateRandArea_s, "CreateRandArea");
    getStaticParam(&mProhibitedCreateArea_s, "ProhibitedCreateArea");
}

bool CreateActorInAreaBasic::init_(sead::Heap* heap) { return true; }

bool CreateActorInAreaBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d20u, 0x10487d24u, 0x1002d660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d640u>>(type);
}

void CreateActorInAreaBasic::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x54));
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x60));
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x78));
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x114);
    if (res_2 == 0) {
        detail::vcallAt<void>(this, 0xc, 0x104);
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0214a200, &CreateActorInAreaBasic::calc_);
BOTW_EXPORT(0x0214a318, &CreateActorInAreaBasic::loadParams_);

BOTW_EXPORT(0x0214a0c0, &CreateActorInAreaBasic::init_);
BOTW_EXPORT(0x0214ac38, &CreateActorInAreaBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
