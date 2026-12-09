// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKokkoRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void KokkoRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

bool KokkoRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x027fb15cu, this, heap); }

bool KokkoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7d4u, 0x1048c7d8u, 0x10117620u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x101175d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101175c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117550u>>(type);
}

BOTW_EXPORT(0x026e797c, &KokkoRoot::loadParams_);

BOTW_EXPORT(0x026e711c, &KokkoRoot::init_);
BOTW_EXPORT(0x026e8ed8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e8f64, &KokkoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
