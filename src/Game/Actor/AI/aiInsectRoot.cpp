// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInsectRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void InsectRoot::loadParams_() {
    botw::abi::call<void>(0x02534b3cu, this); // uking::ai::CapturedActorRoot::loadParams_
    getStaticParam(&mIsEscapeInWater_s, "IsEscapeInWater");
}

bool InsectRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x02534224u, this, heap); }

void InsectRoot::leave_() { botw::abi::call<void>(0x02534b38u, this); }

bool InsectRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5d0u, 0x1048b5d4u, 0x10113e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x10113e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113e60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113e50u>>(type);
}

BOTW_EXPORT(0x026d48a8, &InsectRoot::loadParams_);

BOTW_EXPORT(0x026d4388, &InsectRoot::init_);
BOTW_EXPORT(0x026d4784, &InsectRoot::leave_);
BOTW_EXPORT(0x026d4b3c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d4b8c, &InsectRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d4c88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
