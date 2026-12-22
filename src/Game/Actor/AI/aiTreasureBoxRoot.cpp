// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureBoxRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool TreasureBoxRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0b8u, 0x1048e0bcu, 0x1016ba40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ba30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ba20u>>(type);
}

void TreasureBoxRoot::leave_() {}

void TreasureBoxRoot::loadParams_() {
    getStaticParam(&mInGroundOffsetY_s, "InGroundOffsetY");
    getStaticParam(&mInGroundScale_s, "InGroundScale");
    getStaticParam(&mOnGroundOffsetY_s, "OnGroundOffsetY");
    getStaticParam(&mOnGroundScale_s, "OnGroundScale");
    getStaticParam(&mJumpPower_s, "JumpPower");
    getStaticParam(&mDebugDraw_s, "DebugDraw");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

bool TreasureBoxRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) != 0x03000007u)
        return false;
    if (*reinterpret_cast<const u8*>(rawPtr(mEnableRevival_m)) == 0u) {
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
    } else {
        botw::abi::call<void>(0x0379f010u, rawPtr(mActor), 1u, 0u);
    }
    return true;
}

BOTW_EXPORT(0x0293ef7c, &TreasureBoxRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0293df3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0293ec98, &TreasureBoxRoot::leave_);
BOTW_EXPORT(0x0293ec9c, &TreasureBoxRoot::loadParams_);
BOTW_EXPORT(0x0293edd0, &TreasureBoxRoot::handleMessage_);

} // namespace uking::ai
