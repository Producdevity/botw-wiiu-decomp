// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPlayASSwitch.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_SimpleLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

void PlayASSwitch::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_SimpleLiftable(this, params);
    mSwitchState = 0u;
    virtualCall<void>(&mOffAS_s, 0x4u, 2u);
    const u32 ignore = static_cast<u32>(*reinterpret_cast<const u8*>(rawPtr(mIsIgnoreSameOffAS_s)));
    botw::abi::call<void>(0x037b8798u, this, mOffAS_s.cstr(), ignore, 0u, 0u);
}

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

BOTW_EXPORT(0x027e8f10, &PlayASSwitch::enter_);
BOTW_EXPORT(0x027e9034, &PlayASSwitch::loadParams_);

BOTW_EXPORT(0x027e8f08, &PlayASSwitch::init_);
BOTW_EXPORT(0x027e9030, &PlayASSwitch::leave_);
BOTW_EXPORT(0x027e9228, &PlayASSwitch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
