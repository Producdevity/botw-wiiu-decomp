// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10155428u>;

} // namespace

void SiteBossBowRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    if (!botw::abi::call<bool>(0x030ea31cu, this)) {
        fieldAt<be<s32>>(this, 0xA4u) = 0;
        for (s32 i = 0; i < 4; ++i)
            botw::abi::call<void>(0x028b0eecu, this, i);
    }

    void* ai_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
    if (!botw::abi::call<bool>(0x0315aec8u, ai_ctrl) && fieldAt<be<bool>>(this, 0xA8u)) {
        fieldAt<be<bool>>(this, 0xA8u) = false;
        botw::abi::call<void>(0x02476efcu, rawPtr(mActor), 0, 1);
    }
}

void SiteBossBowRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mArrowRainAttackPower_s, "ArrowRainAttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mReflectArrowAttackPower_s, "ReflectArrowAttackPower");
    getStaticParam(&mDemoName_s, "DemoName");
}

bool SiteBossBowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dae8u, 0x1048daecu, 0x101553d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101553b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101553a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155398u>>(type);
}

BOTW_EXPORT(0x028b10a4, &SiteBossBowRoot::leave_);
BOTW_EXPORT(0x028b1154, &SiteBossBowRoot::loadParams_);

BOTW_EXPORT(0x028b1470, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b14c0, &SiteBossBowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
