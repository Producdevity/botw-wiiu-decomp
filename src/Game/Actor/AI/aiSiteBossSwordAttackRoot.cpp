// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSiteBossSwordAttackRoot.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

bool SiteBossSwordAttackRoot::init_(sead::Heap* heap) {
    constexpr uking::actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x1015a5c0u};
    constexpr u32 kFormatName = 0x028e0544u;
    constexpr u32 kPartsNameFormat = 0x1015a70cu;
    constexpr u32 kRegisterParts = 0x03126af4u;
    constexpr s32 kPartsMgr = 0xbf0;
    constexpr u32 kCreateElectricBall = 0x028dd5bcu;
    constexpr u32 kResetElectricBalls = 0x028dd9dcu;
    constexpr u32 kSetShieldEnabled = 0x028ddbe4u;
    mField90 = static_cast<u16>(mField90 & ~0x10u);
    auto* enemy = uking::actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor));
    if (enemy != nullptr) {
        for (s32 i = 0; i < *mElectricCounterMax_s; ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> name(sead::SafeString::NoInitTag{});
            botw::abi::call<void>(kFormatName, name.ptr(),
                                  detail::globalPtr<const char>(kPartsNameFormat), i);
            botw::abi::call<void>(kRegisterParts, detail::fieldPtr(enemy, kPartsMgr), name.ptr(),
                                  heap);
            botw::abi::call<void>(kCreateElectricBall, this, i);
        }
    }
    botw::abi::call<void>(kResetElectricBalls, this);
    botw::abi::call<void>(kSetShieldEnabled, this, 1);
    return true;
}

void SiteBossSwordAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x028ddbe4u, this, 1u);
    fieldAt<be<u32>>(this, 0x80u) = 0u;
    void* target_pos = detail::fieldPtr(this, 0x84);
    botw::abi::call<void>(0x028dddacu, this, target_pos);
    if (botw::global_at<u8, 0x104633f8u>() != 0u) {
        botw::abi::call<void>(0x028de91cu, this);
        return;
    }

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015a5d0u>;
    void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u);
    if (boss == nullptr) {
        mField90 = static_cast<u16>(static_cast<u16>(mField90) | 2u);
    } else {
        const f32 hp_rate = static_cast<f32>(*rawPtr(mChemicalPlusHPRate_s));
        if ((static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u)) & (1u << 19)) == 0u) {
            if (botw::abi::call<u32>(0x02b7a89cu, hp_rate, rawPtr(mActor)) != 0u) {
                botw::abi::call<void>(0x028de91cu, this);
                return;
            }
        }
        if ((static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u)) & (1u << 19)) != 0u &&
            botw::abi::call<u32>(0x02b7a89cu, static_cast<f32>(*rawPtr(mChemicalPlusHPRate_s)),
                                 rawPtr(mActor)) != 0u) {
            mField90 = static_cast<u16>(static_cast<u16>(mField90) & ~2u);
        } else {
            mField90 = static_cast<u16>(static_cast<u16>(mField90) | 2u);
        }
    }

    if (botw::abi::call<u32>(0x028ded10u, this) != 0u) {
        if (boss != nullptr && (static_cast<u16>(fieldAt<be<u16>>(boss, 0xea4u)) & 4u) != 0u) {
            if ((static_cast<u16>(mField90) & 0x80u) == 0u) {
                mElectricCounter = 0;
                mField90 = static_cast<u16>(static_cast<u16>(mField90) | 0x80u);
                botw::abi::call<void>(0x028de4d4u, this, target_pos);
                return;
            }
            if (static_cast<s32>(mElectricCounter) <
                static_cast<s32>(*rawPtr(mElectricCounterMax_s))) {
                botw::abi::call<void>(0x028de4d4u, this, target_pos);
                return;
            }
            botw::abi::call<void>(0x028dedc0u, this, target_pos);
            return;
        }
    } else if (botw::abi::call<u32>(0x028dee80u, this) != 0u) {
        if ((static_cast<u16>(mField90) & 2u) != 0u) {
            botw::abi::call<void>(0x028de648u, this, target_pos, 0u);
            return;
        }
        botw::abi::call<void>(0x028df040u, this);
        return;
    }

    botw::abi::call<void>(0x028de91cu, this);
}

BOTW_EXPORT(0x028e1114, &SiteBossSwordAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028dfe50, &SiteBossSwordAttackRoot::leave_);
BOTW_EXPORT(0x028dff38, &SiteBossSwordAttackRoot::loadParams_);
BOTW_EXPORT(0x028ddca4, &SiteBossSwordAttackRoot::init_);
BOTW_EXPORT(0x028df08c, &SiteBossSwordAttackRoot::enter_);

} // namespace uking::ai
