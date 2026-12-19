// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyBlownOff.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

StalEnemyBlownOff* StalEnemyBlownOff::construct(StalEnemyBlownOff* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<StalEnemyBlownOff*>(detail::allocObject(0x144u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a8340u);

    for (s32 off = 0x10; off < 0x38; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x38; off < 0x88; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    for (s32 off = 0x88; off < 0x98; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 fill = detail::readGlobal<u32>(0x100a80b0u);
    for (s32 off = 0x98; off < 0xbc; off += 4)
        detail::writeField<u32>(self, off, fill);

    detail::writeField<u32>(self, 0xbc, 0xffffffffu);
    detail::writeField<u32>(self, 0xc0, 0u);
    detail::writeField<u32>(self, 0xc4, 1u);
    detail::writeField<u32>(self, 0xc8, 0xffffffffu);
    detail::writeField<u32>(self, 0xcc, fill);
    detail::writeField<u32>(self, 0xd0, fill);
    detail::writeField<u8>(self, 0xd4, 0u);
    detail::writeField<u8>(self, 0xd5, 0u);
    detail::writeField<u8>(self, 0xd6, 0u);

    for (s32 i = 0; i < 3; ++i) {
        const s32 base = 0xfc + i * 0xc;
        detail::writeField<u32>(self, base + 0x0, detail::readGlobal<u32>(0x10549dd0u));
        detail::writeField<u32>(self, base + 0x4, detail::readGlobal<u32>(0x10549dd4u));
        detail::writeField<u32>(self, base + 0x8, detail::readGlobal<u32>(0x10549dd8u));
    }

    for (s32 off = 0x120; off < 0x130; off += 4)
        detail::writeField<u32>(self, off, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x130));
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x13c));
    return self;
}

bool StalEnemyBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a90cu, 0x1048a908u, 0x100a8090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7ff8u>>(type);
}

bool StalEnemyBlownOff::handleMessage_(const ksys::Message& message) { return false; }

bool StalEnemyBlownOff::isChangeable() const { return static_cast<s32>(mState) >= 2; }

void StalEnemyBlownOff::loadParams_() {
    getStaticParam(&mDownTimeBase_s, "DownTimeBase");
    getStaticParam(&mDownTimeRand_s, "DownTimeRand");
    getStaticParam(&mRecoverTimer_s, "RecoverTimer");
    getStaticParam(&mHeadShotSpeed_s, "HeadShotSpeed");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mHeadSpeedRate_s, "HeadSpeedRate");
    getStaticParam(&mMinHeadSpeedY_s, "MinHeadSpeedY");
    getStaticParam(&mMinHeadSpeedXZ_s, "MinHeadSpeedXZ");
    getStaticParam(&mHeadShotUseAddVec_s, "HeadShotUseAddVec");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mDisableBoneName_s, "DisableBoneName");
    getStaticParam(&mEnableConstraintName_s, "EnableConstraintName");
    getStaticParam(&mUseRagConName_s, "UseRagConName");
    getStaticParam(&mBlownOffASName_s, "BlownOffASName");
    getStaticParam(&mPreUniteASName_s, "PreUniteASName");
    getStaticParam(&mUniteASName_s, "UniteASName");
    getStaticParam(&mDieASName_s, "DieASName");
    getStaticParam(&mHeadRagdollRigidNames_s, "HeadRagdollRigidNames");
    getStaticParam(&mArmRagdollRigidNames_s, "ArmRagdollRigidNames");
    getStaticParam(&mDownBackCtrlOffset_s, "DownBackCtrlOffset");
    getStaticParam(&mDownFrontCtrlOffset_s, "DownFrontCtrlOffset");
    getStaticParam(&mHeadShotAddVec_s, "HeadShotAddVec");
    getStaticParam(&mHeadRotateOffset_s, "HeadRotateOffset");
}

BOTW_EXPORT(0x023ee1a8, &StalEnemyBlownOff::construct);
BOTW_EXPORT(0x023f2894, &StalEnemyBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f2950, &StalEnemyBlownOff::isChangeable);
BOTW_EXPORT(0x023f2968, &StalEnemyBlownOff::handleMessage_);
BOTW_EXPORT(0x023f20b4, &StalEnemyBlownOff::loadParams_);

BOTW_EXPORT(0x028eb580, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
