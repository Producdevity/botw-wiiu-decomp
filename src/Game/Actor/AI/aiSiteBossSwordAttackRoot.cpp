// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSiteBossSwordAttackRoot.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void SiteBossSwordAttackRoot::destroy(SiteBossSwordAttackRoot* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1015ab58u);
#endif
    constexpr uking::actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x1015a5c0u};
    constexpr uking::actor::RuntimeType kActorType{0x10485cd8u, 0x10485cdcu, 0x1015a590u};
    void* actor = detail::ptrOf(self->mActor);
    auto* enemy = uking::actor::dynamicCast<void, kEnemyType>(actor);
    if (enemy != nullptr && rawPtr(self->mElectricCounterMax_s) != nullptr) {
        for (s32 i = 0; i < static_cast<s32>(*rawPtr(self->mElectricCounterMax_s)); ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> name(sead::SafeString::NoInitTag{});
            botw::abi::call<void>(0x028e0544u, name.ptr(),
                                  detail::globalPtr<const char>(0x1015a650u), i);
            void* link =
                botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(enemy, 0xbf0), name.ptr());
            if (botw::abi::call<u32>(0x0378da88u, link) != 0u) {
                botw::GuestLocal<LocalStorage<0x0c>> ref{};
                detail::writeField<u8>(ref.ptr(), 0x00, 0u);
                detail::writeField<u32>(ref.ptr(), 0x04, 0u);
                detail::writeField<u8>(ref.ptr(), 0x08, 0u);
                link =
                    botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(enemy, 0xbf0), name.ptr());
                if (const s32 id = detail::readField<s32>(link, 0x04); id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
                } else {
                    void* mgr = detail::readPtr(link, 0x00);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                    const u8 flag = detail::readField<u8>(link, 0x08);
                    if (void* proc =
                            botw::abi::call<void*>(0x0378d8dcu, mgr, id, static_cast<u32>(flag));
                        proc != nullptr) {
                        void* target = uking::actor::dynamicCast<void, kActorType>(proc);
                        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
            }
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(enemy, 0xbf0), name.ptr());
        }
    }
    botw::abi::call<void>(0x037b7d90u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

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

void SiteBossSwordAttackRoot::calc_() {
    auto* child = vcallGetCurrentChild();
    if (child == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::abi::call<void>(0x028dd9dcu, this);
    botw::abi::call<void>(0x028df30cu, this);

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015a5d0u>;
    if (botw::abi::call<u32>(0x028df40cu, this) != 0u && (static_cast<u16>(mField90) & 4u) == 0u) {
        mField90 = static_cast<u16>(static_cast<u16>(mField90) | 4u);
        if (void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u); boss != nullptr) {
            const u32 repair_time = detail::readField<u32>(rawPtr(mShieldRepairTime_s), 0x00);
            const u32 val_94c = detail::readGlobal<u32>(0x1015a94cu);
            detail::writeField<u32>(boss, 0xef8, val_94c);
            detail::writeField<u32>(boss, 0xef4, repair_time);
            detail::writeField<u32>(boss, 0xef0, repair_time);
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos{};
    botw::abi::call<void>(0x028dddacu, this, target_pos.ptr());

    {
        botw::GuestLocal<sead::SafeString> key_960(sead::SafeString::fromGuestAddr(0x1015a960u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028e0c30u});
        child->setDynamicParamImpl<0x028e0f80u>(target_pos.ptr(), key_960.ptr(), pmf.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_998(sead::SafeString::fromGuestAddr(0x1015a998u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028e0c30u});
        child->setDynamicParamImpl<0x028e0f80u>(detail::fieldPtr(this, 0x84), key_998.ptr(),
                                                pmf.ptr());
    }

    const auto finishWithBoss = [this, &target_pos]() {
        if (void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u); boss != nullptr) {
            botw::abi::call<void>(0x02485fb4u, boss, 0u);
        }
        for (u32 i = 0u; i < 3u; ++i) {
            detail::writeField<u32>(
                this, static_cast<s32>(0x84u + i * 4u),
                detail::readField<u32>(target_pos.ptr(), static_cast<s32>(i * 4u)));
        }
    };

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        finishWithBoss();
        return;
    }

    const bool is_attack_child =
        aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a9a8u)) ||
        aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a96cu)) ||
        aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a97cu));

    if (is_attack_child) {
        if (aiIsChildFailed(vcallGetCurrentChild()) ||
            detail::readBool(*rawPtr(mIsCancelAttack_d))) {
            mField90 = static_cast<u16>(static_cast<u16>(mField90) | 1u);
            botw::abi::call<void>(0x028df4bcu, this, target_pos.ptr());
            finishWithBoss();
            return;
        }
        if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a97cu))) {
            if (void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u);
                boss != nullptr && (detail::readField<u32>(boss, 0xf00) & (1u << 4)) != 0u) {
                mField90 = static_cast<u16>(static_cast<u16>(mField90) | 8u);
            }
        }
        botw::abi::call<void>(0x028df4bcu, this, target_pos.ptr());
        finishWithBoss();
        return;
    }

    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a950u))) {
        if (void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u); boss != nullptr) {
            if ((static_cast<u16>(mField90) & 0x80u) != 0u &&
                static_cast<s32>(mElectricCounter) <
                    static_cast<s32>(*rawPtr(mElectricCounterMax_s))) {
                botw::abi::call<void>(0x028de4d4u, this, target_pos.ptr());
                return;
            }
            if ((detail::readField<u16>(boss, 0xea4) & 4u) != 0u) {
                botw::abi::call<void>(0x028dedc0u, this, target_pos.ptr());
                return;
            }
            if ((detail::readField<u32>(boss, 0xf00) & (1u << 4)) != 0u) {
                mField90 = static_cast<u16>(static_cast<u16>(mField90) | 8u);
            }
        }
        botw::abi::call<void>(0x028df4bcu, this, target_pos.ptr());
        finishWithBoss();
        return;
    }

    if (aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a98cu))) {
        if (void* boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u);
            boss != nullptr && (detail::readField<u32>(boss, 0xf00) & (1u << 4)) != 0u) {
            mField90 = static_cast<u16>(static_cast<u16>(mField90) | 8u);
        }
        botw::abi::call<void>(0x028df4bcu, this, target_pos.ptr());
        finishWithBoss();
        return;
    }

    if (!aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x1015a9b8u)) &&
        botw::abi::call<u32>(0x028df66cu, this) != 0u) {
        botw::abi::call<void>(0x028dedc0u, this, target_pos.ptr());
        mField90 = static_cast<u16>(static_cast<u16>(mField90) & ~1u);
        finishWithBoss();
        return;
    }

    if (detail::readBool(*rawPtr(mIsCancelAttack_d))) {
        aiSetFailed(this);
        return;
    }

    botw::abi::call<void>(0x028de91cu, this);
    mField90 = static_cast<u16>(static_cast<u16>(mField90) & ~1u);
    finishWithBoss();
}

BOTW_EXPORT(0x028dd308, &SiteBossSwordAttackRoot::destroy);
BOTW_EXPORT(0x028e1114, &SiteBossSwordAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028dfe50, &SiteBossSwordAttackRoot::leave_);
BOTW_EXPORT(0x028dff38, &SiteBossSwordAttackRoot::loadParams_);
BOTW_EXPORT(0x028ddca4, &SiteBossSwordAttackRoot::init_);
BOTW_EXPORT(0x028df08c, &SiteBossSwordAttackRoot::enter_);
BOTW_EXPORT(0x028df738, &SiteBossSwordAttackRoot::calc_);

} // namespace uking::ai
