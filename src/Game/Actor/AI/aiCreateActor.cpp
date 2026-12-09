// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCreateActor.h"

namespace uking::ai {

void CreateActor::loadParams_() {
    getStaticParam(&mCreatePriorityState_s, "CreatePriorityState");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorName_s, "ActorName");
}

bool CreateActor::init_(sead::Heap* heap) { return true; }

bool CreateActor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8f0u, 0x1048b8f4u, 0x100de038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de018u>>(type);
}

BOTW_EXPORT(0x02558070, &CreateActor::loadParams_);

BOTW_EXPORT(0x02557c18, &CreateActor::init_);
BOTW_EXPORT(0x025582e4, &CreateActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
