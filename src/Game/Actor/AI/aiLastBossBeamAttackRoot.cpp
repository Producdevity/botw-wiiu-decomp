// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossBeamAttackRoot.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace act_detail = uking::action::detail;

namespace {

using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1011c378u>;
using ShieldActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011c328u>;

constexpr u32 kBeamUpVecAddr = 0x10549de8u;
constexpr u32 kBeamZeroVecAddr = 0x10549dd0u;
constexpr u32 kBeamPlayerShieldMgrAddr = 0x10463f38u;
constexpr f32 kBeamTurnRate = 0.1599999964237213f;
constexpr f32 kBeamMaxTurnRad = 6.2831854820251465f;
constexpr f32 kBeamDamping = 0.9800000190734863f;

inline f32 beamInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, 3.0f) * (est * 0.5f);
}

inline f32 beamNormalizeVec3(std::array<be<f32>, 3>& vec) {
    const f32 x = static_cast<f32>(vec[0]);
    const f32 y = static_cast<f32>(vec[1]);
    const f32 z = static_cast<f32>(vec[2]);
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq_len > 0.0f) {
        const f32 inv = beamInvSqrt(sq_len);
        vec[0] = x * inv;
        vec[1] = y * inv;
        vec[2] = z * inv;
        return sq_len * inv;
    }
    return sq_len;
}

inline void beamCopyVec3Raw(std::array<be<u32>, 12>& mtx, s32 col_offset, const void* src) {
    mtx[static_cast<size_t>(col_offset)] = act_detail::readField<u32>(src, 0);
    mtx[static_cast<size_t>(col_offset + 4)] = act_detail::readField<u32>(src, 4);
    mtx[static_cast<size_t>(col_offset + 8)] = act_detail::readField<u32>(src, 8);
}

inline void beamCopyVec3GlobalToCol(std::array<be<u32>, 12>& mtx, s32 col_offset, u32 guest_addr) {
    mtx[static_cast<size_t>(col_offset)] = act_detail::readGlobal<u32>(guest_addr);
    mtx[static_cast<size_t>(col_offset + 4)] = act_detail::readGlobal<u32>(guest_addr + 4u);
    mtx[static_cast<size_t>(col_offset + 8)] = act_detail::readGlobal<u32>(guest_addr + 8u);
}

struct BeamActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> posX;
    BOTW_PAD(0x208, 0xc);
    be<f32> posY;
    BOTW_PAD(0x218, 0xc);
    be<f32> posZ;
    BOTW_PAD(0x228, 0x108);
    gptr<void> sub330;
};
BOTW_CHECK_OFFSET(BeamActorView, posX, 0x204);
BOTW_CHECK_OFFSET(BeamActorView, posY, 0x214);
BOTW_CHECK_OFFSET(BeamActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(BeamActorView, sub330, 0x330);

struct LastBossView {
    BOTW_PAD(0x0, 0xedc);
    be<s32> stateEdc;
    BOTW_PAD(0xee0, 0x20);
    be<u32> flagsF00;
};
BOTW_CHECK_OFFSET(LastBossView, stateEdc, 0xedc);
BOTW_CHECK_OFFSET(LastBossView, flagsF00, 0xf00);

} // namespace

void LastBossBeamAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<LocalStorage<0x10>> tmp{};
    botw::abi::call<void>(0x02717a38u, this, tmp.ptr());
    botw::abi::call<void>(0x02717becu, this, tmp.ptr());

    const f32 wait = static_cast<f32>(*rawPtr(mWaitTime_s));
    mWaitTimerA = wait;
    mWaitTimerC = -1.0f;
    mWaitTimerB = wait;

    mSpeedA = static_cast<f32>(*rawPtr(mInitSpeed_s));
    mSpeedB = static_cast<f32>(*rawPtr(mInitSpeed_s));

    auto* actor = reinterpret_cast<BeamActorView*>(rawPtr(mActor));
    mStartPosX = static_cast<f32>(actor->posX);
    mStartPosY = static_cast<f32>(actor->posY);
    mStartPosZ = static_cast<f32>(actor->posZ);
    mVelA = 0.0f;
    mVelB = 0.0f;

    const f32 rand_keep = static_cast<f32>(*rawPtr(mRandKeepFrame_s));
    mRandTimerC = -1.0f;
    mRandTimerB = rand_keep;
    mRandTimerA = rand_keep;

    const f32 brake_start = static_cast<f32>(*rawPtr(mBrakeStartFrame_s));
    mBrakeTimerC = -1.0f;
    mBrakeTimerB = brake_start;
    mBrakeTimerA = brake_start;

    if (rawPtr(actor->sub330) != nullptr) {
        botw::GuestLocal<sead::SafeString> bone_name(rodataStr<0x1011c454u>("Bone"));
        botw::abi::call<void>(0x0398863cu, &mBoneSubD4, rawPtr(actor->sub330), bone_name.ptr());
    } else {
        mBoneIdxB = -1;
        mBoneIdxA = -1;
    }

    mFlag7c = 1u;
    auto& flags_b = fieldAt<be<u8>>(this, 0xbu);
    if (static_cast<u8>(*reinterpret_cast<const be<u8>*>(rawPtr(mIsChangeable_s))) != 0u) {
        flags_b = static_cast<u8>(static_cast<u8>(flags_b) | 4u);
    } else {
        flags_b = static_cast<u8>(static_cast<u8>(flags_b) & ~4u);
    }

    botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    auto* boss = reinterpret_cast<LastBossView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr && ((static_cast<u32>(boss->flagsF00) >> 4) & 1u) != 0u) {
        const s32 state = static_cast<s32>(boss->stateEdc);
        if (state == 2 || state == 6 || state == 10) {
            botw::abi::call<void>(0x024875dcu, boss);
            botw::abi::call<void>(0x024873c4u, boss, 0u);
            botw::abi::call<void>(0x024873e8u, boss, 0u);
            botw::abi::call<void>(0x031abb78u, rawPtr(mActor), rodataStr<0x1011c46cu>("EffectA"));
            botw::abi::call<void>(0x031abb78u, rawPtr(mActor), rodataStr<0x1011c45cu>("EffectB"));
            botw::abi::call<void>(0x0359baa8u, rawPtr(mActor), rodataStr<0x1011c46cu>("EffectA"),
                                  0u);
        }
    }
}

void LastBossBeamAttackRoot::calc_() {
    if (static_cast<u8>(mFlag7c) != 0u) {
        mFlag7c = 0u;
        return;
    }

    if (act_detail::readBool(*rawPtr(mIsCreateGuardEffect_s))) {
        void* guard_actor = botw::abi::call<void*>(0x02b62bc8u, act_detail::ptrOf(mActor));
        if (guard_actor != nullptr) {
            auto query_state = [guard_actor]() {
                return act_detail::vcallAt<s32>(guard_actor, 0x1c, 0x44);
            };
            if (query_state() == 12 || query_state() == 9 || query_state() == 11) {
                botw::abi::call<void>(0x0383e968u, act_detail::ptrOf(mActor),
                                      rodataStr<0x1011c50cu>("ShieldDamage"), 2u, 0u);
                void* ui_ctrl = act_detail::readPtr(act_detail::ptrOf(mActor), 0x394);
                if (ui_ctrl != nullptr) {
                    void* shield_slot = act_detail::readGlobalPtr(kBeamPlayerShieldMgrAddr);
                    if (shield_slot != nullptr) {
                        botw::GuestLocal<std::array<u8, 0x0cu>> link{};
                        act_detail::writeField<u8>(link.ptr(), 0, 0u);
                        act_detail::writeField<u32>(link.ptr(), 4, 0u);
                        act_detail::writeField<u8>(link.ptr(), 8, 0u);
                        if (act_detail::readField<s32>(shield_slot, 0x38) == -1) {
                            botw::abi::call<void>(0x031f9dc0u, link.ptr(), 0u);
                        } else {
                            const u32 mgr_id = act_detail::readField<u32>(shield_slot, 0x34);
                            const u32 lock = botw::abi::call<u32>(0x0378d87cu, mgr_id);
                            void* found = botw::abi::call<void*>(
                                0x0378d8dcu, mgr_id, act_detail::readField<u32>(shield_slot, 0x38),
                                static_cast<u32>(act_detail::readField<u8>(shield_slot, 0x3c)));
                            if (found != nullptr) {
                                void* casted = dynamicCast<ShieldActorTypeNode>(found, 0xe8u);
                                botw::abi::call<void>(0x031f9dc0u, link.ptr(), casted);
                            }
                            if (lock != 0u) {
                                botw::abi::call<void>(0x030bb69cu, lock);
                            }
                        }

                        if (act_detail::readField<u32>(link.ptr(), 4) != 0u) {
                            botw::GuestLocal<std::array<u8, 0x0cu>> sub_link{};
                            act_detail::writeField<u8>(sub_link.ptr(), 0, 0u);
                            act_detail::writeField<u32>(sub_link.ptr(), 4, 0u);
                            act_detail::writeField<u8>(sub_link.ptr(), 8, 0u);
                            s32 max_dur = 1;
                            botw::abi::call<void>(0x0200a328u, link.ptr(), sub_link.ptr(), 0u);
                            if (act_detail::readField<u32>(sub_link.ptr(), 4) != 0u) {
                                const u32 name_ptr =
                                    botw::abi::call<u32>(0x030e04c8u, sub_link.ptr());
                                botw::abi::call<void>(0x0370ee34u, ui_ctrl, 44u, name_ptr, 0u);
                                if (botw::abi::call<s32>(0x0200a9f4u, link.ptr(), 0u) == 0) {
                                    max_dur = botw::abi::call<s32>(0x02d40464u, link.ptr());
                                }
                            }
                            const s32 cur_dur = botw::abi::call<s32>(0x02d40360u, link.ptr());
                            const s32 shown_dur =
                                (cur_dur <= 0) ? 1 : (cur_dur > max_dur ? max_dur : cur_dur);
                            botw::GuestLocal<std::array<u8, 0x30u>> fmt_buf{};
                            botw::abi::call<void>(0x027199ecu, fmt_buf.ptr(),
                                                  rodataStr<0x1011c4dcu>("%d"), shown_dur);
                            botw::abi::call<void>(0x0370ee34u, ui_ctrl, 47u, fmt_buf.ptr(), 0u);
                            botw::abi::call<void>(0x031f9d70u, sub_link.ptr(), 2u);
                        }
                        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
                    }
                    botw::abi::call<void>(0x037b8798u, this,
                                          rodataStr<0x1011c4f0u>("Shield_Reduce"), 0u, 3u, 0u);
                }
            }
        }
    }

    botw::GuestLocal<std::array<be<f32>, 3>> look_pos{};
    botw::abi::call<void>(0x02717a38u, this, look_pos.ptr());
    botw::abi::call<void>(0x0294c588u, act_detail::ptrOf(mActor));
    void* effect_ctrl = botw::abi::call<void*>(0x0294c4acu, act_detail::ptrOf(mActor));
    if (effect_ctrl != nullptr) {
        constexpr std::array<u32, 8> kResetEffectFns{
            0x0318e09cu, 0x0318e194u, 0x0318e27cu, 0x0318e310u,
            0x0318e3a8u, 0x0318e4a0u, 0x0318e594u, 0x0318e628u,
        };
        botw::GuestLocal<be<f32>> zero_f{};
        botw::GuestLocal<be<u32>> zero_u{};
        for (u32 fn_addr : kResetEffectFns) {
            *zero_f.ptr() = 0.0f;
            *zero_u.ptr() = 0u;
            botw::abi::call<void>(fn_addr, effect_ctrl, zero_f.ptr(), zero_u.ptr());
        }
    }

    void* beam_ctrl = botw::abi::call<void*>(0x037966a8u, act_detail::ptrOf(mActor));
    if (beam_ctrl == nullptr) {
        act_detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> aim_name(rodataStr<0x1011c4e0u>("\xe7\x85\xa7\xe6\xba\x96"));
    const bool is_aim = botw::abi::call<u32>(kAiIsCurrentChild, this, aim_name.ptr()) != 0u;

    ksys::act::ai::ActionBase* child = nullptr;
    if (is_aim) {
        void* mtx_ptr = act_detail::fieldPtr(this, 0xac);
        botw::abi::call<void>(0x02b7f8a0u, mtx_ptr, act_detail::ptrOf(mActor));

        botw::GuestLocal<std::array<be<f32>, 3>> up_dir{};
        (*up_dir.ptr())[0] = -act_detail::readField<f32>(beam_ctrl, 0x40);
        (*up_dir.ptr())[1] = -act_detail::readField<f32>(beam_ctrl, 0x44);
        (*up_dir.ptr())[2] = -act_detail::readField<f32>(beam_ctrl, 0x48);
        const f32 up_len = beamNormalizeVec3(*up_dir.ptr());
        if (!(up_len >= std::numeric_limits<f32>::epsilon())) {
            const u32 w0 = act_detail::readGlobal<u32>(kBeamUpVecAddr);
            const u32 w1 = act_detail::readGlobal<u32>(kBeamUpVecAddr + 4u);
            const u32 w2 = act_detail::readGlobal<u32>(kBeamUpVecAddr + 8u);
            be<u32> b0(w0);
            be<u32> b1(w1);
            be<u32> b2(w2);
            std::memcpy(&(*up_dir.ptr())[0], &b0, sizeof(u32));
            std::memcpy(&(*up_dir.ptr())[1], &b1, sizeof(u32));
            std::memcpy(&(*up_dir.ptr())[2], &b2, sizeof(u32));
        }

        void* actor = act_detail::ptrOf(mActor);
        botw::GuestLocal<std::array<be<f32>, 3>> diff{};
        (*diff.ptr())[0] =
            static_cast<f32>((*look_pos.ptr())[0]) - act_detail::readField<f32>(actor, 0x204);
        (*diff.ptr())[1] =
            static_cast<f32>((*look_pos.ptr())[1]) - act_detail::readField<f32>(actor, 0x214);
        (*diff.ptr())[2] =
            static_cast<f32>((*look_pos.ptr())[2]) - act_detail::readField<f32>(actor, 0x224);

        botw::abi::call<void>(0x037cfcc4u, diff.ptr(), diff.ptr(), up_dir.ptr());
        beamNormalizeVec3(*diff.ptr());
        botw::abi::call<void>(0x02b7fe28u, mtx_ptr, diff.ptr(), up_dir.ptr(), kBeamTurnRate,
                              kBeamMaxTurnRad, 0.0f, 1u);

        botw::GuestLocal<std::array<be<u32>, 12>> beam_mtx{};
        auto& mtx = *beam_mtx.ptr();
        for (s32 row = 0; row < 3; ++row) {
            const s32 src_off = 0xac + row * 12;
            mtx[static_cast<size_t>(row * 4 + 0)] = act_detail::readField<u32>(this, src_off);
            mtx[static_cast<size_t>(row * 4 + 1)] = act_detail::readField<u32>(this, src_off + 4);
            mtx[static_cast<size_t>(row * 4 + 2)] = act_detail::readField<u32>(this, src_off + 8);
        }
        beamCopyVec3GlobalToCol(mtx, 3, kBeamZeroVecAddr);

        if (act_detail::readBool(*rawPtr(mIsMove_s))) {
            botw::GuestLocal<std::array<be<u32>, 3>> move_pos{};
            botw::abi::call<void>(0x02717f08u, this, move_pos.ptr(), look_pos.ptr());
            beamCopyVec3Raw(mtx, 3, move_pos.ptr());
        } else {
            beamCopyVec3Raw(mtx, 3, look_pos.ptr());
        }
        botw::abi::call<void>(0x0344b07cu, beam_ctrl, beam_mtx.ptr());
        child = vcallGetCurrentChild();
    } else {
        botw::GuestLocal<std::array<be<f32>, 3>> beam_vel{};
        botw::abi::call<void>(0x0344a890u, beam_ctrl, beam_vel.ptr());
        (*beam_vel.ptr())[0] = static_cast<f32>((*beam_vel.ptr())[0]) * kBeamDamping;
        (*beam_vel.ptr())[1] = static_cast<f32>((*beam_vel.ptr())[1]) * kBeamDamping;
        (*beam_vel.ptr())[2] = static_cast<f32>((*beam_vel.ptr())[2]) * kBeamDamping;
        botw::abi::call<void>(0x0344ae90u, beam_ctrl, beam_vel.ptr());
        child = vcallGetCurrentChild();
    }

    const bool done = (act_detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u) ||
                      (act_detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u);
    if (!done) {
        ksys::act::ai::ActionBase* target_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key_target(rodataStr<0x1011c500u>("TargetPos"));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x02719b70u;
        target_child->setDynamicParamImpl<0x02719d24u>(look_pos.ptr(), key_target.ptr(),
                                                       setter.ptr());
        return;
    }

    botw::GuestLocal<sead::SafeString> aim_check(
        rodataStr<0x1011c4e0u>("\xe7\x85\xa7\xe6\xba\x96"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, aim_check.ptr()) != 0u) {
        botw::abi::call<void>(0x0271865cu, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> charge_name(
        rodataStr<0x1011c51cu>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, charge_name.ptr()) != 0u) {
        botw::abi::call<void>(0x0271866cu, this, look_pos.ptr());
        return;
    }

    botw::GuestLocal<sead::SafeString> fire_name(
        rodataStr<0x1011c4e8u>("\xe7\x99\xba\xe5\xb0\x84"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, fire_name.ptr()) != 0u) {
        u8* zero_vec = botw::global_ptr_at<u8, kBeamZeroVecAddr>();
        botw::abi::call<void>(0x0344ae90u, beam_ctrl, zero_vec);
        botw::abi::call<void>(0x0344afc8u, beam_ctrl, zero_vec);
        void* effect_ctrl2 = botw::abi::call<void*>(0x0294c4acu, act_detail::ptrOf(mActor));
        if (effect_ctrl2 != nullptr) {
            constexpr std::array<u32, 8> kStopEffectFns{
                0x0318e6c0u, 0x0318e788u, 0x0318e850u, 0x0318e8e0u,
                0x0318eb90u, 0x0318ec58u, 0x0318ed20u, 0x0318edb0u,
            };
            for (u32 fn_addr : kStopEffectFns) {
                botw::abi::call<void>(fn_addr, effect_ctrl2);
            }
        }
        botw::abi::call<void>(0x029505e4u, act_detail::ptrOf(mActor), look_pos.ptr());
        botw::abi::call<void>(0x0294c588u, act_detail::ptrOf(mActor));
        act_detail::setFinished(this);
    }
}

bool LastBossBeamAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8a8u, 0x1048c8a4u, 0x1011c318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011c2a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011c290u>>(type);
}

void LastBossBeamAttackRoot::loadParams_() {
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mAccel_s, "Accel");
    getStaticParam(&mKeepDistanceRand_s, "KeepDistanceRand");
    getStaticParam(&mRandKeepFrame_s, "RandKeepFrame");
    getStaticParam(&mBrakeStartFrame_s, "BrakeStartFrame");
    getStaticParam(&mMoveYSpeed_s, "MoveYSpeed");
    getStaticParam(&mIsMove_s, "IsMove");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsCreateGuardEffect_s, "IsCreateGuardEffect");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
}

BOTW_EXPORT(0x02717ca0, &LastBossBeamAttackRoot::enter_);
BOTW_EXPORT(0x027187c4, &LastBossBeamAttackRoot::calc_);
BOTW_EXPORT(0x02719eb8, &LastBossBeamAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02719328, &LastBossBeamAttackRoot::loadParams_);

} // namespace uking::ai
