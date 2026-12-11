// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmEscapeDie.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

template <u32 Addr> bool isCurrentChild(void* self, const char* fallback) {
    botw::GuestLocal<SafeStringView> name;
    name->vtable = 0x10263910u;
    name->cstr = rodataStr<Addr>(fallback);
    return botw::abi::call<u32>(0x037b82e8u, self, name.ptr()) != 0;
}

} // namespace

bool SwarmEscapeDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd40u, 0x1048dd3cu, 0x10161888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10161878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10161868u>>(type);
}

bool SwarmEscapeDie::init_(sead::Heap* heap) { return true; }

void SwarmEscapeDie::calc_() {
    const f32 timeLimit = static_cast<f32>(static_cast<s32>(*rawPtr(mTime_s)));
    if (static_cast<f32>(mTimer) > timeLimit || botw::abi::call<u32>(0x0290bf54u, this) != 0) {
        botw::abi::call<void>(0x030ea2ccu, this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mTimer);
    void* child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0cu, 4) != 0 || virtualCall<u32>(child, 0x0cu, 3) != 0) {
        if (isCurrentChild<0x101618f0u>(this, "Wait")) {
            botw::abi::call<void>(0x0290bb58u, this);
        } else if (isCurrentChild<0x101618f8u>(this, "Rise")) {
            botw::abi::call<void>(0x0290c0d8u, this);
        } else {
            botw::abi::call<void>(0x030ea2ccu, this);
        }
        return;
    }

    if (isCurrentChild<0x10161900u>(this, "Move"))
        botw::abi::call<void>(0x0290bfecu, this);
}

void SwarmEscapeDie::leave_() {}

void SwarmEscapeDie::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseHeight_s, "RiseHeight");
    getStaticParam(&mRiseDist_s, "RiseDist");
    getStaticParam(&mEndDist_s, "EndDist");
}

BOTW_EXPORT(0x0290c5ec, &SwarmEscapeDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0290bafc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290bb50, &SwarmEscapeDie::init_);
BOTW_EXPORT(0x0290c184, &SwarmEscapeDie::calc_);
BOTW_EXPORT(0x0290c340, &SwarmEscapeDie::leave_);
BOTW_EXPORT(0x0290c344, &SwarmEscapeDie::loadParams_);

} // namespace uking::ai
