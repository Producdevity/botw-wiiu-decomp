// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMasterSwordBase100EnemyRoot.h"

namespace uking::ai {

bool MasterSwordBase100EnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc08u, 0x1048cc0cu, 0x10126598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10126588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10126578u>>(type);
}

bool MasterSwordBase100EnemyRoot::init_(sead::Heap* heap) { return true; }

void MasterSwordBase100EnemyRoot::leave_() {}

void MasterSwordBase100EnemyRoot::loadParams_() {
    getStaticParam(&mKillAttentionWaitFrame_s, "KillAttentionWaitFrame");
}

BOTW_EXPORT(0x0275f7c4, &MasterSwordBase100EnemyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0275ebf8, &MasterSwordBase100EnemyRoot::init_);
BOTW_EXPORT(0x0275ef90, &MasterSwordBase100EnemyRoot::leave_);
BOTW_EXPORT(0x0275ef94, &MasterSwordBase100EnemyRoot::loadParams_);

} // namespace uking::ai
