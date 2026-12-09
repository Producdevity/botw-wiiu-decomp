// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddNodeNodeCarried.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AddNodeNodeCarried::loadParams_() {
    botw::abi::call<void>(0x024beb4cu, this); // uking::ai::AddCarriedBase::loadParams_
    getStaticParam(&mMyNode_s, "MyNode");
    getStaticParam(&mNodeRotOffset_s, "NodeRotOffset");
}

bool AddNodeNodeCarried::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024be03cu, this, heap);
}

void AddNodeNodeCarried::leave_() { botw::abi::call<void>(0x024be9c8u, this); }

bool AddNodeNodeCarried::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b170u, 0x1048b16cu, 0x100c7234u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b154u, 0x1048b158u, 0x100c7224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7204u>>(type);
}

BOTW_EXPORT(0x024c0220, &AddNodeNodeCarried::loadParams_);

BOTW_EXPORT(0x024c0214, &AddNodeNodeCarried::init_);
BOTW_EXPORT(0x024c021c, &AddNodeNodeCarried::leave_);
BOTW_EXPORT(0x024c052c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c0584, &AddNodeNodeCarried::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
