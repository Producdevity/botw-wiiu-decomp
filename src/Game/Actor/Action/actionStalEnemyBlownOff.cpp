// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyBlownOff.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

f32 invSqrtStalBlownOff(f32 x) {
    const f32 half = detail::readGlobal<f32>(0x100a80c0u);
    const f32 three = detail::readGlobal<f32>(0x100a80c4u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half;
    const f32 corr = -std::fmaf(est_sq, x, -three);
    return corr * half_est;
}

void buildNegatedBodyDir(void* phys_body, f32 zero_f, f32 eps, std::array<be<f32>, 3>* out_dir) {
    const u32 neg_x_bits = detail::readField<u32>(phys_body, 0x40) ^ 0x80000000u;
    const u32 neg_y_bits = detail::readField<u32>(phys_body, 0x44) ^ 0x80000000u;
    const u32 neg_z_bits = detail::readField<u32>(phys_body, 0x48) ^ 0x80000000u;
    f32 nx = std::bit_cast<f32>(neg_x_bits);
    f32 ny = std::bit_cast<f32>(neg_y_bits);
    f32 nz = std::bit_cast<f32>(neg_z_bits);
    f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    if (len_sq > zero_f) {
        const f32 inv = invSqrtStalBlownOff(len_sq);
        nx *= inv;
        ny *= inv;
        nz *= inv;
        len_sq *= inv;
        if (len_sq < eps) {
            detail::copyWords(out_dir, detail::globalPtr(0x10549de8u), 3u);
        } else {
            (*out_dir)[0] = nx;
            (*out_dir)[1] = ny;
            (*out_dir)[2] = nz;
        }
    } else if (len_sq < eps) {
        detail::copyWords(out_dir, detail::globalPtr(0x10549de8u), 3u);
    } else {
        detail::writeField<u32>(out_dir, 0x0, neg_x_bits);
        detail::writeField<u32>(out_dir, 0x4, neg_y_bits);
        detail::writeField<u32>(out_dir, 0x8, neg_z_bits);
    }
}

void syncBodyVelocity(void* self, void* phys_body) {
    botw::GuestLocal<std::array<be<f32>, 3>> raw_vel{};
    botw::abi::call<void>(0x0344c0b8u, phys_body, raw_vel.ptr());
    botw::GuestLocal<std::array<be<f32>, 3>> copy_vel{};
    detail::copyWords(copy_vel.ptr(), raw_vel.ptr(), 3u);
    botw::abi::call<void>(0x023f0dd0u, self, copy_vel.ptr());
}

void clampAndApplyVerticalVel(void* self, void* phys_body, u32 zero_bits, f32 half_f) {
    botw::GuestLocal<std::array<be<f32>, 3>> vel{};
    botw::abi::call<void>(0x0344a890u, phys_body, vel.ptr());
    detail::writeField<u32>(vel.ptr(), 0x0, zero_bits);
    detail::writeField<u32>(vel.ptr(), 0x8, zero_bits);
    if (detail::readField<u8>(self, 0xd6) == 0u) {
        const f32 vy = detail::readField<f32>(vel.ptr(), 0x4);
        if (vy > detail::readGlobal<f32>(0x100a80ccu))
            detail::writeField<f32>(vel.ptr(), 0x4, vy * half_f);
    }
    botw::abi::call<void>(0x0344ae90u, phys_body, vel.ptr());
}

} // namespace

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

void StalEnemyBlownOff::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const s32 countdown = detail::readField<s32>(this, 0xc0);
    if (countdown > 0) {
        const s32 next = countdown - 1;
        detail::writeField<s32>(this, 0xc0, next);
        if (next == 0) {
            void* obj = botw::abi::call<void*>(0x02b5bb34u, actor);
            botw::abi::call<void>(0x02b5dab8u, obj);
        }
    }

    botw::abi::call<void>(0x023f04fcu, this);

    void* hp_ptr = detail::vcallAt<void*>(actor, 0xe8, 0x2bc);
    const f32 zero_f = detail::readGlobal<f32>(0x100a80b0u);
    const u32 zero_bits = detail::readGlobal<u32>(0x100a80b0u);
    if (hp_ptr != nullptr && detail::readField<s32>(hp_ptr, 0) < 1 &&
        static_cast<s32>(mState) < 5) {
        detail::writeField<u8>(this, 0xd5, 0u);
        mState = 6;
        botw::abi::call<void>(0x023f062cu, this, 1u);
        botw::abi::call<void>(0x02b16f7cu, actor);
        botw::abi::call<void>(0x023ee554u, this, &mDieASName_s);
        botw::abi::call<void>(0x023ee5d4u, this, detail::readField<u32>(this, 0xc4), zero_f);
        const u32 die_timer_bits = detail::readGlobal<u32>(0x100a814cu);
        const u32 rate_bits = detail::readGlobal<u32>(0x100a80b4u);
        detail::writeField<u32>(this, 0x98, die_timer_bits);
        detail::writeField<u32>(this, 0x9c, die_timer_bits);
        detail::writeField<u32>(this, 0xa0, rate_bits);
        botw::abi::call<void>(0x023f0688u, this);
        botw::abi::call<void>(0x02b5ecd4u, actor);
    }

    constexpr actor::RuntimeType kEnemyType{0x10485ce0u, 0x10485ce4u, 0x100a80a0u};
    if (actor::dynamicCast<void, kEnemyType>(actor) == nullptr)
        return;

    void* holder = detail::readPtr(actor, 0x3a0);
    void* anim_ctrl = holder != nullptr ? detail::readPtr(holder, 0x58) : nullptr;
    void* phys_body = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys_body == nullptr)
        return;

    const f32 eps = detail::readGlobal<f32>(0x100a80bcu);
    if (detail::readField<f32>(this, 0xa4) > eps) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xa4));
        if (!(detail::readField<f32>(this, 0xa4) > eps)) {
            const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
            if (detail::readField<u8>(mDisableBoneName_s.cstr(), 0) == empty_ch) {
                botw::abi::call<void>(0x023f0690u, this, 0u);
            } else {
                botw::abi::call<void>(0x023f0720u, this, 0u, &mDisableBoneName_s);
            }
            if (detail::readField<u8>(mEnableConstraintName_s.cstr(), 0) != empty_ch)
                botw::abi::call<void>(0x023f0720u, this, 1u, &mEnableConstraintName_s);
        }
    }

    if (detail::readField<u8>(this, 0xd4) != 0u)
        detail::writeField<u8>(this, 0xd4, 0u);

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x98));
    const f32 one_f = detail::readGlobal<f32>(0x100a80e8u);
    const f32 half_f = detail::readGlobal<f32>(0x100a80c0u);

    if (anim_ctrl != nullptr) {
        switch (static_cast<u32>(mState)) {
        case 0u: {
            botw::abi::call<void>(0x023f0becu, this);
            syncBodyVelocity(this, phys_body);
            void* sub550 = detail::readPtr(actor, 0x550);
            if (sub550 != nullptr && botw::abi::call<u32>(0x02b0c8e4u, sub550) != 0u) {
                botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 9u, 0u,
                                      detail::readField<f32>(this, 0xcc));
                mState = 2;
            }
            break;
        }
        case 2u:
            botw::abi::call<void>(0x023f0becu, this);
            syncBodyVelocity(this, phys_body);
            mState = 3;
            botw::abi::call<void>(0x023f00e8u, this, 0u, 0u);
            break;
        case 3u:
            botw::abi::call<void>(0x023f0becu, this);
            syncBodyVelocity(this, phys_body);
            break;
        case 4u: {
            syncBodyVelocity(this, phys_body);
            botw::GuestLocal<std::array<be<f32>, 12>> mtx{};
            botw::abi::call<void>(0x0344e6a0u, phys_body, mtx.ptr());
            detail::copyWords(detail::fieldPtr(this, 0xd8), mtx.ptr(), 3u);
            detail::copyWords(detail::fieldPtr(this, 0xe4), detail::fieldPtr(mtx.ptr(), 0x10), 3u);
            detail::copyWords(detail::fieldPtr(this, 0xf0), detail::fieldPtr(mtx.ptr(), 0x20), 3u);
            botw::GuestLocal<std::array<be<f32>, 3>> dir_vec{};
            buildNegatedBodyDir(phys_body, zero_f, eps, dir_vec.ptr());
            botw::abi::call<void>(0x02b7fec8u, detail::fieldPtr(this, 0xd8), dir_vec.ptr(),
                                  detail::readGlobal<f32>(0x100a8150u),
                                  detail::readGlobal<f32>(0x100a8154u), zero_f);
            botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0xd8), phys_body);
            break;
        }
        case 5u: {
            const f32 dur = botw::abi::call<f32>(0x023f0434u, this);
            f32 cur = detail::readField<f32>(this, 0x98);
            if (cur < zero_f) {
                cur = zero_f;
            } else if (cur > dur) {
                cur = dur;
            }
            f32 weight = one_f - (cur / dur);
            if (weight < zero_f) {
                weight = zero_f;
            } else if (weight > one_f) {
                weight = one_f;
            }
            botw::abi::call<void>(0x0380f834u, anim_ctrl, 0xffffffffu, weight);
            if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
                botw::abi::call<void>(0x0344bafcu, phys_body);
                setFinished();
                return;
            }
            break;
        }
        case 6u:
            botw::abi::call<void>(0x023f0becu, this);
            syncBodyVelocity(this, phys_body);
            if (!(detail::readField<f32>(this, 0x98) > eps) ||
                botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
                botw::abi::call<void>(0x02b5ed54u, actor, detail::globalPtr(0x10549dd0u));
                detail::vcallAt<void>(actor, 0xe8, 0x1b4, 0u);
                setFinished();
            }
            return;
        default:
            break;
        }
    }

    if (detail::readField<u8>(this, 0xd5) == 0u) {
        if (!(detail::readField<f32>(this, 0x98) > eps)) {
            botw::abi::call<void>(0x023f1170u, this);
            detail::writeField<u8>(this, 0xd5, 1u);
            botw::abi::call<void>(0x023ee554u, this, &mPreUniteASName_s);
            const u32 rec_bits = detail::readField<u32>(detail::ptrOf(mRecoverTimer_s), 0);
            const u32 rate_bits = detail::readGlobal<u32>(0x100a80b4u);
            mState = 4;
            detail::writeField<u32>(this, 0xb0, rec_bits);
            detail::writeField<u32>(this, 0xb4, rec_bits);
            detail::writeField<u32>(this, 0xb8, rate_bits);
            botw::abi::call<void>(0x023f00e8u, this, 0u, 0u);

            if (phys_body != nullptr) {
                if (detail::readField<u8>(this, 0xd6) == 0u) {
                    clampAndApplyVerticalVel(this, phys_body, zero_bits, half_f);
                } else {
                    botw::GuestLocal<std::array<be<f32>, 3>> vel{};
                    botw::abi::call<void>(0x0344a890u, phys_body, vel.ptr());
                    detail::writeField<u32>(vel.ptr(), 0x0, zero_bits);
                    detail::writeField<u32>(vel.ptr(), 0x8, zero_bits);
                    botw::abi::call<void>(0x0344ae90u, phys_body, vel.ptr());
                    botw::GuestLocal<std::array<be<f32>, 3>> up_vel{};
                    detail::writeField<u32>(up_vel.ptr(), 0x0, zero_bits);
                    detail::writeField<u32>(up_vel.ptr(), 0x4,
                                            detail::readGlobal<u32>(0x100a8158u));
                    detail::writeField<u32>(up_vel.ptr(), 0x8, zero_bits);
                    botw::abi::call<void>(0x0344b794u, phys_body, up_vel.ptr());
                }
                botw::abi::call<void>(0x023f062cu, this, 1u);
                botw::abi::call<void>(0x02b16f24u, phys_body);
                if (detail::readField<u8>(this, 0xd6) == 0u) {
                    botw::GuestLocal<be<u32>> tag{};
                    *tag = 3u;
                    botw::abi::call<void>(0x0344baccu, phys_body, tag.ptr());
                    *tag = 0u;
                    botw::abi::call<void>(0x0344baccu, phys_body, tag.ptr());
                    *tag = 1u;
                    botw::abi::call<void>(0x0344baccu, phys_body, tag.ptr());
                }
            }

            if (anim_ctrl != nullptr)
                botw::abi::call<void>(0x0380f834u, anim_ctrl, 0xffffffffu, zero_f);
            botw::abi::call<void>(0x023ee5d4u, this, detail::readField<u32>(this, 0xc4), zero_f);
            void* link_ptr = detail::fieldPtr(this, 0x130);
            if (botw::abi::call<u32>(0x0378db34u, link_ptr) != 0u)
                botw::abi::call<void>(0x02b74a10u, actor, link_ptr);
            botw::abi::call<void>(0x0378da14u, link_ptr);
        }
        return;
    }

    if (phys_body != nullptr) {
        clampAndApplyVerticalVel(this, phys_body, zero_bits, half_f);
        if (static_cast<s32>(mState) == 5)
            botw::abi::call<void>(0x0344afc8u, phys_body, detail::globalPtr(0x10549dd0u));
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xb0));
    if (static_cast<s32>(mState) == 4 && anim_ctrl != nullptr) {
        const f32 cur = detail::readField<f32>(this, 0xb0);
        const f32 max_t = detail::readField<f32>(detail::ptrOf(mRecoverTimer_s), 0);
        f32 t = cur / max_t;
        if (t < zero_f) {
            t = zero_f;
        } else if (t > one_f) {
            t = one_f;
        }
        const f32 inv_t =
            static_cast<f32>(detail::readGlobal<f64>(0x100a8160u) - static_cast<f64>(t));
        f32 weight = inv_t * inv_t;
        const f32 min_w = detail::readGlobal<f32>(0x100a8120u);
        if (weight < min_w) {
            weight = min_w;
        } else if (weight > one_f) {
            weight = one_f;
        }
        botw::abi::call<void>(0x023ee5d4u, this, detail::readField<u32>(this, 0xc4), weight);
    }

    if (!(detail::readField<f32>(this, 0xb0) > eps) && static_cast<s32>(mState) == 4) {
        botw::abi::call<void>(0x023f0688u, this);
        botw::abi::call<void>(0x023ee5d4u, this, detail::readField<u32>(this, 0xc4), one_f);
        botw::abi::call<void>(0x023f11c4u, this, zero_f);
        botw::abi::call<void>(0x023f00e8u, this, 0u, 1u);
        botw::abi::call<void>(0x023ee554u, this, &mUniteASName_s);
        mState = 5;

        botw::GuestLocal<std::array<be<f32>, 3>> dir_vec{};
        buildNegatedBodyDir(phys_body, zero_f, eps, dir_vec.ptr());
        botw::abi::call<void>(0x02b81420u, detail::fieldPtr(this, 0xd8), dir_vec.ptr());
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0xd8), phys_body);
        botw::abi::call<void>(0x02b5c81cu, detail::ptrOf(mActor), 0u);
        const u32 finish_dur_bits = std::bit_cast<u32>(botw::abi::call<f32>(0x023f0434u, this));
        detail::writeField<u32>(this, 0x98, finish_dur_bits);
        detail::writeField<u32>(this, 0x9c, finish_dur_bits);
        detail::writeField<u32>(this, 0xa0, detail::readGlobal<u32>(0x100a80b4u));
    }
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
BOTW_EXPORT(0x023f11e8, &StalEnemyBlownOff::calc_);
BOTW_EXPORT(0x023f2894, &StalEnemyBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f2950, &StalEnemyBlownOff::isChangeable);
BOTW_EXPORT(0x023f2968, &StalEnemyBlownOff::handleMessage_);
BOTW_EXPORT(0x023f20b4, &StalEnemyBlownOff::loadParams_);

BOTW_EXPORT(0x028eb580, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
