// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossBeamMove.h"

#include <array>

#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

using PriestBeamContactIter = std::array<be<u32>, 5>;

} // namespace

void PriestBossBeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mContactWaitFrame_s, "ContactWaitFrame");
    getStaticParam(&mReflectDeccel_s, "ReflectDeccel");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void PriestBossBeamMove::calc_() {
    if (!detail::ptrOf(mBeamBody) || !detail::ptrOf(mSensorBody) || !detail::ptrOf(mAttackBody)) {
        detail::setFailed(this);
        return;
    }

    void* const actor = detail::ptrOf(mActor);
    void* const beam_body = detail::ptrOf(mBeamBody);
    void* const sub64 = detail::readPtr(beam_body, 0x64);
    if (sub64 != nullptr && detail::readField<u32>(sub64, 0x08) != 0u) {
        botw::GuestLocal<PriestBeamContactIter> check_it{};
        botw::abi::call<void>(0x034cefacu, check_it.ptr(), detail::fieldPtr(sub64, 0x34),
                              detail::readField<u32>(sub64, 0x08));
        if (static_cast<u32>((*check_it)[0]) != static_cast<u32>((*check_it)[2])) {
            void* const cur_sub64 = detail::readPtr(detail::ptrOf(mBeamBody), 0x64);
            const u32 list_ptr = detail::readField<u32>(cur_sub64, 0x08);
            botw::GuestLocal<PriestBeamContactIter> it{};
            botw::GuestLocal<PriestBeamContactIter> end{};
            botw::abi::call<void>(0x034cefacu, it.ptr(), detail::fieldPtr(cur_sub64, 0x34),
                                  list_ptr);
            botw::abi::call<void>(0x034cf0b4u, end.ptr(), detail::fieldPtr(cur_sub64, 0x34),
                                  list_ptr, 1u);
            while (static_cast<u32>((*it)[0]) != static_cast<u32>((*end)[0])) {
                botw::GuestLocal<actor::ActorAccess::Data> access{};
                const u32 item =
                    detail::readField<u32>(detail::globalPtr(static_cast<u32>((*it)[0])), 0x0);
                const u32 link_ptr = detail::readField<u32>(detail::globalPtr(item), 0x4);
                botw::abi::call<void>(0x0339e4d4u, access.ptr(), link_ptr);
                if (detail::ptrOf(access->mProc) != nullptr &&
                    botw::abi::call<u32>(0x0208a71cu, this, access.ptr(),
                                         detail::fieldPtr(detail::globalPtr(item), 0x30)) == 0u) {
                    botw::abi::call<void>(0x034cf17cu, it.ptr(), &mHitPos, 0u);
                    mIsAttackOver = 1u;
                    botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
                    break;
                }
                botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);

                u32 cur = static_cast<u32>((*it)[0]);
                const u32 cap_end = static_cast<u32>((*it)[2]);
                do {
                    cur += 4u;
                    (*it)[0] = cur;
                    if (cur == cap_end)
                        break;
                } while (
                    (detail::readField<u8>(detail::globalPtr(detail::readGlobal<u32>(cur)), 0x44) &
                     1u) != 0u);
            }
        }
    }

    if (botw::abi::call<u32>(0x02c19940u, actor) != 0u) {
        if (void* const hit = botw::abi::call<void*>(0x02c19904u, actor, 0u); hit != nullptr) {
            mIsHit = 1u;
            if (botw::abi::call<u32>(0x0208a82cu, this, hit) != 0u) {
                botw::abi::call<void>(0x0208a954u, this, hit);
                return;
            }
            if (botw::abi::call<u32>(0x0208abc4u, this, hit) != 0u) {
                botw::abi::call<void>(0x0208abd0u, this, hit);
                return;
            }
            void* const pos = botw::abi::call<void*>(0x0208a934u, this, hit);
            botw::abi::call<void>(0x0208af44u, this, pos);
            detail::setFinished(this);
            return;
        }
    }

    if (mIsAttackOver == 0u) {
        const f32 speed = static_cast<f32>(mSpeed);
        const f32 eps = detail::readGlobal<f32>(0x10010db0u);

        botw::GuestLocal<sead::Vector3f> vel{};
        vel->x = static_cast<f32>(mDir.x) * speed;
        vel->y = static_cast<f32>(mDir.y) * speed;
        vel->z = static_cast<f32>(mDir.z) * speed;
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mBeamBody), vel.ptr(), eps);

        const f32 speed_sensor = static_cast<f32>(mSpeed);
        vel->x = static_cast<f32>(mDir.x) * speed_sensor;
        vel->y = static_cast<f32>(mDir.y) * speed_sensor;
        vel->z = static_cast<f32>(mDir.z) * speed_sensor;
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mSensorBody), vel.ptr(), eps);
        return;
    }

    botw::abi::call<void>(0x0208af44u, this, &mHitPos);
    void* const player = botw::abi::call<void*>(0x02b62e38u);
    if (detail::readGlobal<u32>(0x10486330u) == 0u) {
        detail::writeGlobal<u32>(0x10486330u, 1u);
        detail::writeGlobal<u32>(0x10486334u, 0x10010d7cu);
    }

    if (player == nullptr ||
        detail::vcallAt<u32>(player, 0xe8, 0x0c, detail::globalPtr(0x10486334u)) == 0u ||
        mIsHit != 0u || detail::vcallAt<u32>(player, 0xe8, 0x534) == 0u ||
        !(static_cast<s32>(mContactWaitCounter) <
          static_cast<s32>(*detail::ptrOf(mContactWaitFrame_s)))) {
        detail::setFinished(this);
        return;
    }

    mContactWaitCounter = static_cast<s32>(mContactWaitCounter) + 1;
}

void PriestBossBeamMove::leave_() {}

bool PriestBossBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870f4u, 0x104870f0u, 0x10010d2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010cfcu>>(type);
}

bool PriestBossBeamMove::isFinished() {
    constexpr u32 kIsInContact = 0x02c19940u;
    constexpr u32 kGetContact = 0x02c19904u;
    constexpr u32 kIsReflected = 0x0208a82cu;
    constexpr u32 kIsGuarded = 0x0208abc4u;
    constexpr u32 kGetTransform = 0x03488a30u;
    constexpr u32 kSetTransform = 0x03486cd4u;
    constexpr u32 kSetVelocity = 0x03489708u;
    constexpr u32 kZeroVector = 0x10549dd0u;
    auto* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(kIsInContact, actor) != 0u) {
        const auto* contact = botw::abi::call<const void*>(kGetContact, actor, 0);
        if (contact != nullptr && (botw::abi::call<u32>(kIsReflected, this, contact) != 0u ||
                                   botw::abi::call<u32>(kIsGuarded, this, contact) != 0u)) {
            return mFlags.isOn(Flag_Finished);
        }
    }
    if (mIsHit != 0u)
        return mFlags.isOn(Flag_Finished);
    if (mIsAttackOver == 0u || !mFlags.isOn(Flag_Finished))
        return false;
    if (mIsStopped == 0u) {
        botw::GuestLocal<actor::Mtx34> mtx;
        botw::abi::call<void>(kGetTransform, detail::ptrOf(mBeamBody), mtx.ptr());
        botw::abi::call<void>(kSetTransform, detail::ptrOf(mAttackBody), mtx.ptr(), 1);
        botw::abi::call<void>(kSetVelocity, detail::ptrOf(mAttackBody),
                              detail::globalPtr(kZeroVector), std::numeric_limits<f32>::epsilon());
        mIsStopped = 1;
    }
    return true;
}

BOTW_EXPORT(0x0208b620, &PriestBossBeamMove::loadParams_);

BOTW_EXPORT(0x0208a09c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208b05c, &PriestBossBeamMove::calc_);
BOTW_EXPORT(0x0208b4f8, &PriestBossBeamMove::leave_);
BOTW_EXPORT(0x0208ba3c, &PriestBossBeamMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0208b4fc, &PriestBossBeamMove::isFinished);

} // namespace uking::action
