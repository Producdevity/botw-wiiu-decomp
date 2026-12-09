// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCreateActorWithTarget.h"

namespace uking::ai {

void CreateActorWithTarget::loadParams_() {
    getStaticParam(&mCreateNewActorInterval_s, "CreateNewActorInterval");
    getStaticParam(&mCreateBasePosNum_s, "CreateBasePosNum");
    getStaticParam(&mCreateContinueTime_s, "CreateContinueTime");
    getStaticParam(&mAfterWaitTime_s, "AfterWaitTime");
    getStaticParam(&mIsAllowCreateNoSafeArea_s, "IsAllowCreateNoSafeArea");
    getStaticParam(&mIsRotateTargetDir_s, "IsRotateTargetDir");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mBaseOffset_s, "BaseOffset");
    getStaticParam(&mCreateRandArea_s, "CreateRandArea");
    getStaticParam(&mProhibitedCreateArea_s, "ProhibitedCreateArea");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool CreateActorWithTarget::init_(sead::Heap* heap) { return true; }

bool CreateActorWithTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8fcu, 0x1048b8f8u, 0x100de220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de200u>>(type);
}

BOTW_EXPORT(0x02558a1c, &CreateActorWithTarget::loadParams_);

BOTW_EXPORT(0x025585cc, &CreateActorWithTarget::init_);
BOTW_EXPORT(0x02559cec, &CreateActorWithTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
