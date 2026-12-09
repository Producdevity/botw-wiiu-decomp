// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartRoot.h"

namespace uking::ai {

bool StalPartRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc8cu, 0x1048dc90u, 0x1015eef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015eee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015eed4u>>(type);
}

bool StalPartRoot::init_(sead::Heap* heap) { return true; }

void StalPartRoot::loadParams_() { getStaticParam(&mInvincibleTime_s, "InvincibleTime"); }

BOTW_EXPORT(0x028ff5d4, &StalPartRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fec94, &StalPartRoot::init_);
BOTW_EXPORT(0x028ff250, &StalPartRoot::loadParams_);

} // namespace uking::ai
