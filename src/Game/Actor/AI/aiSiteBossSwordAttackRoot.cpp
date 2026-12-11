// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSiteBossSwordAttackRoot.h"

namespace uking::ai {

bool SiteBossSwordAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db80u, 0x1048db84u, 0x1015a4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015a490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015a480u>>(type);
}

void SiteBossSwordAttackRoot::leave_() {
    struct SiteBossActorView {
        BOTW_PAD(0x00, 0xea4);
        be<u16> mFlagsEA4{};
    };
    BOTW_CHECK_OFFSET(SiteBossActorView, mFlagsEA4, 0xea4);

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015a5d0u>;
    if (auto* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<SiteBossActorView*>(boss);
        view->mFlagsEA4 = static_cast<u16>((static_cast<u16>(view->mFlagsEA4) | 0x80u) & 0xf7ffu);
        botw::GuestLocal<LocalStorage<0x4c>> name_buf;
        for (s32 i = 0; i < 16; ++i) {
            botw::abi::call<void>(0x028e06dcu, name_buf.ptr(), rodataStr<0x1015a9ccu>("IronPile%d"),
                                  i);
            botw::abi::call<void>(0x02488990u, boss, name_buf.ptr());
        }
    }
    mField90 = static_cast<u16>(static_cast<u16>(mField90) & ~0x10u);
    mElectricCounter = static_cast<s32>(*rawPtr(mElectricCounterMax_s)) + 1;
}

void SiteBossSwordAttackRoot::loadParams_() {
    getStaticParam(&mCloseAttackRate_s, "CloseAttackRate");
    getStaticParam(&mChemicalPlusRate_s, "ChemicalPlusRate");
    getStaticParam(&mThrowAttackPower_s, "ThrowAttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mThrowMinDamage_s, "ThrowMinDamage");
    getStaticParam(&mThrowRate_s, "ThrowRate");
    getStaticParam(&mPillarMax_s, "PillarMax");
    getStaticParam(&mElectricCounterMax_s, "ElectricCounterMax");
    getStaticParam(&mChemicalPlusHPRate_s, "ChemicalPlusHPRate");
    getStaticParam(&mShieldRepairTime_s, "ShieldRepairTime");
    getStaticParam(&mFirstAttackHPRate_s, "FirstAttackHPRate");
    getStaticParam(&mSecondAttackHPRate_s, "SecondAttackHPRate");
    getStaticParam(&mBeamAttackHPRate_s, "BeamAttackHPRate");
    getStaticParam(&mElectricBallScaleTime_s, "ElectricBallScaleTime");
    getStaticParam(&mElectricBallScale_s, "ElectricBallScale");
    getStaticParam(&mElectricBallRange_s, "ElectricBallRange");
    getStaticParam(&mThrowDist_s, "ThrowDist");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mEntryPointName_s, "EntryPointName");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
}

BOTW_EXPORT(0x028e1114, &SiteBossSwordAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028dfe50, &SiteBossSwordAttackRoot::leave_);
BOTW_EXPORT(0x028dff38, &SiteBossSwordAttackRoot::loadParams_);

} // namespace uking::ai
