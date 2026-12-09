// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPickShootItemRoot.h"

namespace uking::ai {

bool PickShootItemRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cff4u, 0x1048cff8u, 0x10136a28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136a18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136a08u>>(type);
}

void PickShootItemRoot::loadParams_() { getStaticParam(&mRemainTime_s, "RemainTime"); }

BOTW_EXPORT(0x027e7cf0, &PickShootItemRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e7dac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e7bbc, &PickShootItemRoot::loadParams_);

} // namespace uking::ai
