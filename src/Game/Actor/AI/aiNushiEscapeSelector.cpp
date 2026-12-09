// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNushiEscapeSelector.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool NushiEscapeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf08u, 0x1048cf0cu, 0x101338b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101338a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133894u>>(type);
}

bool NushiEscapeSelector::init_(sead::Heap* heap) { return true; }

void NushiEscapeSelector::leave_() {}

void NushiEscapeSelector::loadParams_() {
    getStaticParam(&mNumOfAllowedEscapes_s, "NumOfAllowedEscapes");
}

BOTW_EXPORT(0x027d69a8, &NushiEscapeSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d65cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027d6620, &NushiEscapeSelector::init_);
BOTW_EXPORT(0x027d6870, &NushiEscapeSelector::leave_);
BOTW_EXPORT(0x027d6874, &NushiEscapeSelector::loadParams_);

BOTW_EXPORT(0x027d6560, (&constructAiZero<NushiEscapeSelector, kAiCtor, 0x1013393cu>));

} // namespace uking::ai
