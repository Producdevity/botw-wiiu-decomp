// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiWolfLinkChainAttack.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isWolfLinkCurrentChild(const ksys::act::ai::Ai* self, u32 guest_str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

f32 invSqrtWolfLink(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void playWolfLinkAnimRate(void* anim_ctrl, f32 rate) {
    botw::GuestLocal<std::array<be<u32>, 2>> anim_name{};
    const auto& src_name = botw::global_at<std::array<be<u32>, 2>, 0x10175270u>();
    std::memcpy(anim_name.ptr(), &src_name, sizeof(src_name));
    botw::abi::call<void>(0x0370e720u, anim_ctrl, 0u, 0u, anim_name.ptr(), rate);
}

} // namespace

bool WolfLinkChainAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e33cu, 0x1048e338u, 0x101752b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101752a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175290u>>(type);
}

void WolfLinkChainAttack::loadParams_() {
    getStaticParam(&mNumAttacks_s, "NumAttacks");
    getStaticParam(&mAnimalUnitRate_s, "AnimalUnitRate");
    getStaticParam(&mBeginEndAnimASPlayRate_s, "BeginEndAnimASPlayRate");
    getStaticParam(&mTurnAnimPlayRate_s, "TurnAnimPlayRate");
    getStaticParam(&mAttackAnimPlayRate_s, "AttackAnimPlayRate");
    getStaticParam(&mAttackAnimMinDistance_s, "AttackAnimMinDistance");
    getStaticParam(&mAttackDistanceOffset_s, "AttackDistanceOffset");
    getStaticParam(&mIsInvincible_s, "IsInvincible");
    getStaticParam(&mIsIncrementHitOnMiss_s, "IsIncrementHitOnMiss");
}

void WolfLinkChainAttack::calc_() {
    if (vcallSelf<s32, 0x2cu>(this) != 0 || vcallSelf<s32, 0x24u>(this) != 0)
        return;

    void* actor = detail::ptrOf(mActor);
    void* anim_ctrl = detail::readPtr(actor, 0x394);
    if (anim_ctrl == nullptr) {
        setFailed();
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x10175310u);
    const f32 anim_param = detail::readGlobal<f32>(0x101753a0u);

    if (isWolfLinkCurrentChild(this, 0x101753f8u)) {
        playWolfLinkAnimRate(detail::readPtr(detail::ptrOf(mActor), 0x394),
                             static_cast<f32>(*detail::ptrOf(mTurnAnimPlayRate_s)));
        botw::abi::call<void>(0x03713060u, anim_ctrl, 0x10u, 0u, anim_param);
    } else if (isWolfLinkCurrentChild(this, 0x101753bcu)) {
        playWolfLinkAnimRate(anim_ctrl, static_cast<f32>(*detail::ptrOf(mAttackAnimPlayRate_s)));
        void* mover = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (mover != nullptr)
            botw::abi::call<void>(0x0344eb70u, mover, zero);
        botw::abi::call<void>(0x03713060u, anim_ctrl, 0x10u, 0u, anim_param);
    } else {
        auto* cur_anim = botw::abi::call<sead::SafeString*>(0x0370e458u, anim_ctrl, 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_anim(
            sead::SafeString::fromGuestAddr(0x101753b4u));
        if (!cur_anim->isEqual(*target_anim)) {
            playWolfLinkAnimRate(anim_ctrl,
                                 static_cast<f32>(*detail::ptrOf(mBeginEndAnimASPlayRate_s)));
        }
        botw::abi::call<void>(0x03713060u, anim_ctrl, 0x10u, 0u, anim_param);
    }

    ActionBase* child = vcallGetCurrentChild();
    if (child == nullptr)
        return;

    const f32 dist_limit = detail::readGlobal<f32>(0x10175348u);
    const f32 half = detail::readGlobal<f32>(0x1017538cu);

    if (detail::vcallAt<s32>(child, 0x0c, 0x2c) != 0 ||
        detail::vcallAt<s32>(child, 0x0c, 0x24) != 0) {
        if (isWolfLinkCurrentChild(this, 0x101753d4u)) {
            botw::abi::call<void>(0x0298efecu, this);
            return;
        }
        if (isWolfLinkCurrentChild(this, 0x101753c4u)) {
            botw::abi::call<void>(0x0298f09cu, this);
            return;
        }
        if (isWolfLinkCurrentChild(this, 0x101753f8u)) {
            void* target_actor = detail::readPtr(this, 0x84);
            const f32 front_x = detail::readField<f32>(target_actor, 0x200);
            const f32 front_y = detail::readField<f32>(target_actor, 0x210);
            const f32 front_z = detail::readField<f32>(target_actor, 0x220);
            const f32 pos_x = detail::readField<f32>(target_actor, 0x204);
            const f32 pos_y = detail::readField<f32>(target_actor, 0x214);
            const f32 pos_z = detail::readField<f32>(target_actor, 0x224);

            f32 dir_x = detail::readField<f32>(target_actor, 0x850) - pos_x;
            f32 dir_y = detail::readField<f32>(target_actor, 0x854) - pos_y;
            f32 dir_z = detail::readField<f32>(target_actor, 0x858) - pos_z;
            const f32 sq_len = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));

            f32 len = sq_len;
            if (sq_len > zero) {
                const f32 inv = invSqrtWolfLink(sq_len, half, detail::readGlobal<f32>(0x10175390u));
                len = sq_len * inv;
                dir_z = dir_z * inv;
                dir_x = dir_x * inv;
                dir_y = dir_y * inv;
            }

            const f32 base_angle = detail::readGlobal<f32>(0x101753a4u);
            const f32 angle_scale = detail::readGlobal<f32>(0x101753a8u);
            const f32 max_angle = detail::readGlobal<f32>(0x101753acu);
            const f32 deg_to_rad = detail::readGlobal<f32>(0x101753b0u);

            const f32 raw_angle = std::fmaf(angle_scale, len / dist_limit, base_angle);
            f32 clamped_angle = raw_angle;
            if (raw_angle < base_angle)
                clamped_angle = base_angle;
            else if (raw_angle > max_angle)
                clamped_angle = max_angle;

            const f32 dot = std::fmaf(front_z, dir_z, front_x * dir_x + front_y * dir_y);
            const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, clamped_angle * deg_to_rad);
            if (dot < cos_limit) {
                botw::abi::call<void>(0x0298f09cu, this);
                return;
            }
            botw::abi::call<void>(0x0298f2c0u, this);
            return;
        }
        if (isWolfLinkCurrentChild(this, 0x101753bcu)) {
            s32 hits = detail::readField<s32>(this, 0x80);
            if (detail::readField<u8>(this, 0x7c) != 0u ||
                detail::readBool(*detail::ptrOf(mIsIncrementHitOnMiss_s))) {
                hits += 1;
                detail::writeField<s32>(this, 0x80, hits);
            }
            if (hits < static_cast<s32>(*detail::ptrOf(mNumAttacks_s)) &&
                botw::abi::call<s32>(0x0298f43cu, this) != 0) {
                botw::abi::call<void>(0x0298f09cu, this);
                return;
            }
            if (botw::abi::call<s32>(0x0298f8e8u, this) > 0) {
                setFinished();
                return;
            }
            botw::abi::call<void>(0x0298faa4u, this);
            return;
        }
        if (isWolfLinkCurrentChild(this, 0x101753e0u))
            setFinished();
    }

    if (isWolfLinkCurrentChild(this, 0x101753c4u)) {
        ActionBase* cur_child = vcallGetCurrentChild();
        void* target_actor = detail::readPtr(this, 0x84);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101753ecu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x029908ccu});
        if (cur_child->setDynamicParamImpl<0x02990a8cu>(detail::fieldPtr(target_actor, 0x850),
                                                        key.ptr(), setter.ptr())) {
            void* dist_actor = detail::readPtr(this, 0x84);
            const f32 dx = detail::readField<f32>(dist_actor, 0x204) -
                           detail::readField<f32>(dist_actor, 0x850);
            const f32 dz = detail::readField<f32>(dist_actor, 0x224) -
                           detail::readField<f32>(dist_actor, 0x858);
            const f32 sq_dist = std::fmaf(dx, dx, dz * dz);

            f32 inv = zero;
            if (sq_dist > zero) {
                inv = invSqrtWolfLink(sq_dist, half, detail::readGlobal<f32>(0x10175390u));
            }
            const f32 dist =
                std::fmaf(inv, sq_dist, static_cast<f32>(*detail::ptrOf(mAttackDistanceOffset_s)));
            if (dist > dist_limit)
                return;
        }
        botw::abi::call<void>(0x0298f09cu, this);
        return;
    }

    if (isWolfLinkCurrentChild(this, 0x101753bcu) &&
        botw::abi::call<s32>(0x02c19940u, detail::readPtr(this, 0x84)) != 0) {
        botw::abi::call<void>(0x0298fab4u, this, detail::fieldPtr(this, 0x70));
        detail::writeField<u8>(this, 0x7c, 1u);
    }
}

BOTW_EXPORT(0x02990c20, &WolfLinkChainAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0298ed4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02990538, &WolfLinkChainAttack::loadParams_);
BOTW_EXPORT(0x0298fae0, &WolfLinkChainAttack::calc_);

} // namespace uking::ai
