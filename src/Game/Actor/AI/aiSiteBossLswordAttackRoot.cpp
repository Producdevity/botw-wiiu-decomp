// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordAttackRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool SiteBossLswordAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db08u, 0x1048db0cu, 0x1015607cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015606cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015605cu>>(type);
}

void SiteBossLswordAttackRoot::calc_() {
    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x028b6890u, this, target_pos.ptr());

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child == nullptr) {
        botw::abi::call<void>(0x028b7888u, this, target_pos.ptr());
        return;
    }

    botw::GuestLocal<sead::Vector3f> look_pos;
    detail::writeField<u32>(look_pos.ptr(), 0x0, detail::readField<u32>(target_pos.ptr(), 0x0));
    look_pos->y = static_cast<f32>(target_pos->y) + detail::readGlobal<f32>(0x104633c4u);
    detail::writeField<u32>(look_pos.ptr(), 0x8, detail::readField<u32>(target_pos.ptr(), 0x8));
    botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), look_pos.ptr());

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10156370u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028b8618u});
        child->setDynamicParamImpl<0x028b8968u>(target_pos.ptr(), key.ptr(), pmf.ptr());
    }

    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_6360(sead::SafeString::fromGuestAddr(0x10156360u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6360.ptr()) != 0u) {
            if (child->callVirtual<u32>(0x24u) == 0u) {
                botw::abi::call<void>(0x028b7320u, this);
                return;
            }
            if (detail::readField<u8>(this, 0x51) == 0u &&
                botw::abi::call<u32>(0x02b7a89cu, detail::ptrOf(mActor),
                                     static_cast<f32>(*detail::ptrOf(mChemicalPlusHPRate_s))) !=
                    0u &&
                randomU32(globalRandom(), 100u) < 20u) {
                botw::abi::call<void>(0x028b70c4u, this, target_pos.ptr());
                return;
            }
            setFailed();
            return;
        }
        botw::GuestLocal<sead::SafeString> key_6358(sead::SafeString::fromGuestAddr(0x10156358u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6358.ptr()) == 0u) {
            detail::writeField<u8>(this, 0x50, 1u);
            botw::abi::call<void>(0x028b7888u, this, target_pos.ptr());
            return;
        }
        if (detail::readField<u8>(this, 0x51) == 0u &&
            !detail::readBool(*detail::ptrOf(mIsCancelAttack_d))) {
            setFinished();
            return;
        }
        setFailed();
        return;
    }

    bool is_attack_child = true;
    {
        botw::GuestLocal<sead::SafeString> key_6360(sead::SafeString::fromGuestAddr(0x10156360u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6360.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> key_6358(
                sead::SafeString::fromGuestAddr(0x10156358u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6358.ptr()) == 0u) {
                is_attack_child = false;
            }
        }
    }
    if (!is_attack_child)
        return;

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x98));
    if (detail::readField<f32>(this, 0x98) > detail::readGlobal<f32>(0x101562acu))
        return;

    if (action::dynamicCastActor<void, 0x10487aa4u, 0x10487aa0u, 0x101560ccu>(
            detail::ptrOf(mActor)) == nullptr) {
        return;
    }
    if (botw::abi::call<u32>(0x024884e8u, detail::ptrOf(mActor),
                             detail::readGlobal<f32>(0x1015634cu)) == 0u) {
        return;
    }

    botw::GuestLocal<u8> out_flag{};
    *out_flag = 0u;
    if (botw::abi::call<u32>(0x02488150u, out_flag.ptr(), detail::ptrOf(mActor),
                             detail::fieldPtr(this, 0x6c), detail::readGlobal<f32>(0x10156350u),
                             detail::readGlobal<f32>(0x10156354u)) == 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x02b7a89cu, detail::ptrOf(mActor),
                             static_cast<f32>(*detail::ptrOf(mChemicalPlusHPRate_s))) != 0u) {
        if (detail::readField<u8>(this, 0x51) != 0u) {
            setFailed();
            return;
        }
        botw::abi::call<void>(0x028b7968u, this, target_pos.ptr());
        detail::writeField<u8>(this, 0x51, 1u);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_6360_b(sead::SafeString::fromGuestAddr(0x10156360u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6360_b.ptr()) != 0u) {
        if (detail::readField<u8>(this, 0x51) != 0u) {
            setFailed();
            return;
        }
        if (randomU32(globalRandom(), 100u) < 3u) {
            botw::abi::call<void>(0x028b6944u, this, target_pos.ptr(), 0u);
            detail::writeField<u8>(this, 0x51, 1u);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> key_6358_b(sead::SafeString::fromGuestAddr(0x10156358u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_6358_b.ptr()) != 0u) {
        botw::abi::call<void>(0x028b6c38u, this, target_pos.ptr(), 0u);
    }
}

void SiteBossLswordAttackRoot::leave_() {}

void SiteBossLswordAttackRoot::loadParams_() {
    getStaticParam(&mHighSlashRate_s, "HighSlashRate");
    getStaticParam(&mWhirlSlashRate_s, "WhirlSlashRate");
    getStaticParam(&mFireBallRate_s, "FireBallRate");
    getStaticParam(&mCrossSlashRate_s, "CrossSlashRate");
    getStaticParam(&mTornadoAttackRate_s, "TornadoAttackRate");
    getStaticParam(&mChemicalPlusHPRate_s, "ChemicalPlusHPRate");
    getStaticParam(&mIsFarDist_s, "IsFarDist");
    getStaticParam(&mPatternShiftFirstLifeRate_s, "PatternShiftFirstLifeRate");
    getStaticParam(&mReturnWaitCount_s, "ReturnWaitCount");
    getStaticParam(&mForceApproachCount_s, "ForceApproachCount");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
}

BOTW_EXPORT(0x028b7ac8, &SiteBossLswordAttackRoot::calc_);
BOTW_EXPORT(0x028b8afc, &SiteBossLswordAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b8008, &SiteBossLswordAttackRoot::leave_);
BOTW_EXPORT(0x028b800c, &SiteBossLswordAttackRoot::loadParams_);

} // namespace uking::ai
