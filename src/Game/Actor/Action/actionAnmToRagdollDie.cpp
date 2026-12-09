// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmToRagdollDie.h"

namespace uking::action {

void AnmToRagdollDie::loadParams_() {
    getStaticParam(&mChangeRagdollFrame_s, "ChangeRagdollFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mRagdollControllerName_s, "RagdollControllerName");
}

bool AnmToRagdollDie::init_(sead::Heap* heap) { return true; }

void AnmToRagdollDie::leave_() {}

bool AnmToRagdollDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048759cu, 0x10487598u, 0x10019da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019d88u>>(type);
}

BOTW_EXPORT(0x020d34b4, &AnmToRagdollDie::loadParams_);

BOTW_EXPORT(0x020d2abc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d2b10, &AnmToRagdollDie::init_);
BOTW_EXPORT(0x020d34b0, &AnmToRagdollDie::leave_);
BOTW_EXPORT(0x020d365c, &AnmToRagdollDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
