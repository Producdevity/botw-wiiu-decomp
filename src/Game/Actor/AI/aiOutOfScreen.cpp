// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOutOfScreen.h"

namespace uking::ai {

bool OutOfScreen::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfb0u, 0x1048cfacu, 0x10135fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135fb0u>>(type);
}

bool OutOfScreen::init_(sead::Heap* heap) { return true; }

void OutOfScreen::loadParams_() {
    getStaticParam(&mUpdateInterval_s, "UpdateInterval");
    getStaticParam(&mTagetDistance_s, "TagetDistance");
    getStaticParam(&mDeleteDistance_s, "DeleteDistance");
}

BOTW_EXPORT(0x027e5400, &OutOfScreen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e48f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e494c, &OutOfScreen::init_);
BOTW_EXPORT(0x027e4fd8, &OutOfScreen::loadParams_);

} // namespace uking::ai
