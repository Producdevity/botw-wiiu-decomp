// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPlayASSwitch.h"

namespace uking::ai {

void PlayASSwitch::loadParams_() {
    getStaticParam(&mIsIgnoreSameOnAS_s, "IsIgnoreSameOnAS");
    getStaticParam(&mIsIgnoreSameOffAS_s, "IsIgnoreSameOffAS");
    getStaticParam(&mOnAS_s, "OnAS");
    getStaticParam(&mOffAS_s, "OffAS");
}

bool PlayASSwitch::init_(sead::Heap* heap) { return true; }

void PlayASSwitch::leave_() {}

bool PlayASSwitch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b268u, 0x1048b264u, 0x10136f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10136f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136f18u>>(type);
}

BOTW_EXPORT(0x027e9034, &PlayASSwitch::loadParams_);

BOTW_EXPORT(0x027e8f08, &PlayASSwitch::init_);
BOTW_EXPORT(0x027e9030, &PlayASSwitch::leave_);
BOTW_EXPORT(0x027e9228, &PlayASSwitch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
