// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSlide.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

void stopSlideEffect(void* effect) {
    void* sub10 = detail::readPtr(effect, 0x10);
    void* sub14 = detail::readPtr(effect, 0x14);
    const u32 val14 = detail::readField<u32>(sub14, 0x00);
    botw::abi::call<void>(0x03b9f470u, sub10, detail::globalPtr(0x101d86a0u), val14);
    botw::abi::call<void>(0x03ba12a8u, sub10, effect, detail::globalPtr(0x101d86a0u), val14);
    botw::abi::call<void>(0x03b95ad8u, effect, 0xffffffffu);
}

bool isSlideEffectActive(const gptr<void>& effect_ptr, u32 handle_id) {
    void* effect = detail::ptrOf(effect_ptr);
    return effect != nullptr && detail::readField<u32>(effect, 0x0c) == handle_id;
}

} // namespace

void PlayerSlide::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00020000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x00000080u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00200000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00000080u);

    const auto* p700 = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 700);
    const f32 blend_f = detail::readGlobal<f32>(0x101d86b8u);
    if (p700 != nullptr && static_cast<s32>(*p700) < 1) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d86ccu),
                              1u, blend_f);
        return;
    }

    botw::GuestLocal<be<u32>> dir{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), dir.ptr());
    const u32 ang16b8 = detail::readField<u32>(detail::ptrOf(mActor), 0x16b8);
    const s64 diff = static_cast<s64>(static_cast<u64>(ang16b8)) -
                     static_cast<s64>(static_cast<u64>(static_cast<u32>(*dir)));
    const s64 abs_diff = botw::abi::call<s64>(0x037cd5bcu, diff);

    if (abs_diff < 0x38000000LL) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d86c4u),
                              1u, blend_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0,
                                static_cast<f32>(*mFrontSlideMaxSpeedF_s));
    } else {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d86c4u),
                              1u, blend_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0,
                                static_cast<f32>(*mBackSlideMaxSpeedF_s));
    }

    const f32 c_86bc = detail::readGlobal<f32>(0x101d86bcu);
    const f32 eff_time = static_cast<f32>(*mEffectContTime_s);
    const f32 up_time = static_cast<f32>(*mUpKeyInvalidTime_s);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, blend_f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, eff_time);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, eff_time);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1310, blend_f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x130c, up_time);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1308, up_time);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1314, c_86bc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1318, c_86bc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x131c, blend_f);

    const f32 c_86c0 = detail::readGlobal<f32>(0x101d86c0u);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, c_86c0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, c_86c0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, c_86c0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, c_86c0);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, c_86c0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                            detail::readField<u32>(detail::ptrOf(mActor), 0x16b8));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1b0c, c_86c0);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);

    if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); comp != nullptr) {
        botw::abi::call<void>(0x03448a5cu, comp, 1u);
        botw::abi::call<void>(0x0344c438u, comp, 1u);
        void* sub24 = detail::readPtr(comp, 0x24);
        detail::writeField<u32>(sub24, 0x7c, 1u);
        void* param_dst = botw::abi::call<void*>(0x03456f94u, sub24);
        detail::writeField<f32>(param_dst, 0x08, static_cast<f32>(*mMaxSlipSpeed_s));
        detail::writeField<f32>(param_dst, 0x0c, static_cast<f32>(*mSlipSpeedAdd_s));
        detail::writeField<f32>(param_dst, 0x00, static_cast<f32>(*mLimitAngleDegStart_s));
    }
}

void PlayerSlide::calc_() {
    const f32 c_86d8 = detail::readGlobal<f32>(0x101d86d8u);
    const f32 c_86c0 = detail::readGlobal<f32>(0x101d86c0u);

    bool use_86d8 = false;
    if (detail::readField<s32>(detail::ptrOf(mActor), 0x16d0) == 5) {
        const u32 val16bc = detail::readField<u32>(detail::ptrOf(mActor), 0x16bc);
        const s64 abs_16bc =
            botw::abi::call<s64>(0x037cd5bcu, static_cast<s64>(static_cast<u64>(val16bc)));
        const f32 prod =
            detail::readGlobal<f32>(0x101e4398u) * detail::readGlobal<f32>(0x101d86dcu);
        const u64 u_limit = botw::abi::call<u64>(0x0421184cu, prod);
        if (abs_16bc < static_cast<s64>(static_cast<u64>(static_cast<u32>(u_limit))))
            use_86d8 = true;
    }

    const f32 vel_init = use_86d8 ? c_86d8 : c_86c0;
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, vel_init);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, vel_init);

    const f32 blend_f = detail::readGlobal<f32>(0x101d86b8u);
    const f32 c_86e0 = detail::readGlobal<f32>(0x101d86e0u);
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        if (!isSlideEffectActive(mEffect34, static_cast<u32>(mEffect38))) {
            const u64 handle = botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor),
                                                    detail::globalPtr(0x101d86f8u));
            mEffect34 = detail::globalPtr(static_cast<u32>(handle >> 32));
            mEffect38 = static_cast<u32>(handle);
            const f32 eff_time = static_cast<f32>(*mEffectContTime_s);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, blend_f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, eff_time);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, eff_time);
        }
    } else if (detail::readField<f32>(detail::ptrOf(mActor), 0x12fc) > c_86e0) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));
    } else if (isSlideEffectActive(mEffect34, static_cast<u32>(mEffect38))) {
        stopSlideEffect(detail::ptrOf(mEffect34));
        mEffect34 = nullptr;
        mEffect38 = 0u;
    }

    if (detail::readField<f32>(detail::ptrOf(mActor), 0x1308) > c_86e0)
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x1308));
    else
        mChangeableFlag = 1u;

    const u32 ang16b8 = detail::readField<u32>(detail::ptrOf(mActor), 0x16b8);
    if (botw::abi::call<u32>(0x02da1f18u, detail::ptrOf(mActor)) != 0u) {
        if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) == 0u) {
            botw::abi::call<void>(0x02cd4eecu, this);
            if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u) {
                detail::writeField<f32>(detail::ptrOf(mActor), 0x1b0c,
                                        detail::readGlobal<f32>(0x101d86e4u));
            }
            if (!(detail::readField<f32>(detail::ptrOf(mActor), 0x1308) > c_86e0) &&
                ((detail::readField<u32>(detail::ptrOf(mActor), 0x894) >> 18) & 1u) == 0u &&
                detail::readField<s32>(detail::ptrOf(mActor), 0x16d0) != 5) {
                bool do_switch = false;
                if (detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > c_86d8) {
                    botw::GuestLocal<be<u32>> dir{};
                    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), dir.ptr());
                    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
                    botw::GuestLocal<be<u32>> a_diff{
                        (detail::readField<u32>(detail::ptrOf(mActor), 0x16a0) -
                         static_cast<u32>(*dir)) &
                        mask};
                    botw::GuestLocal<be<u32>> a_lim{mask & 0x40000000u};
                    if (botw::abi::call<u32>(0x02d69d4cu, detail::ptrOf(mActor), a_diff.ptr(),
                                             a_lim.ptr()) == 1u &&
                        detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u) {
                        do_switch = true;
                    }
                }
                if (!do_switch && detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > c_86d8 &&
                    detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) == 0u) {
                    do_switch = true;
                }
                if (do_switch) {
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101d8700u), 1u, blend_f);
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
                }
            }
        } else {
            botw::abi::call<void>(0x02cd4e94u, this);
            if (!(detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > c_86d8)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d86f0u), 1u, blend_f);
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
            }
        }
    } else if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        if (detail::readField<s32>(detail::ptrOf(mActor), 0x16d0) != 5) {
            botw::abi::call<void>(0x02cd4e94u, this);
            botw::GuestLocal<sead::Vector3f> pos{};
            *pos = botw::global_at<sead::Vector3f, 0x10549dd0u>();
            if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                comp != nullptr && (detail::readField<u32>(comp, 0xe8) & 0x100u) != 0u) {
                botw::abi::call<void>(0x0344f17cu, comp, pos.ptr());
            }
            const f32 dy =
                detail::readField<f32>(detail::ptrOf(mActor), 0x260) - static_cast<f32>(pos->y);
            if (dy > detail::readGlobal<f32>(0x101d86e8u)) {
                setFinished();
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
        }
    }

    botw::GuestLocal<be<u32>> target_ang{};
    if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) == 0u) {
        *target_ang = (detail::readField<u32>(detail::ptrOf(mActor), 0x1694) + 0x80000000u) &
                      detail::readGlobal<u32>(0x1031c9f4u);
    } else {
        *target_ang = detail::readField<u32>(detail::ptrOf(mActor), 0x1694);
    }
    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor), target_ang.ptr(), 0x10000000u,
                          0x04000000u, detail::readGlobal<f32>(0x101d86ecu));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, ang16b8);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    if (detail::readField<f32>(detail::ptrOf(mActor), 0x260) >
        detail::readGlobal<f32>(0x101d86e8u)) {
        if (detail::readField<f32>(detail::ptrOf(mActor), 0x1314) > c_86e0) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x1314));
            return;
        }
        setFinished();
        return;
    }

    const f32 c_86bc = detail::readGlobal<f32>(0x101d86bcu);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x131c, blend_f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1314, c_86bc);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1318, c_86bc);
}

void PlayerSlide::leave_() {
    if (isSlideEffectActive(mEffect34, static_cast<u32>(mEffect38)))
        stopSlideEffect(detail::ptrOf(mEffect34));

    void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (comp == nullptr)
        return;

    botw::abi::call<void>(0x0344c438u, comp, 0u);
    detail::writeField<u32>(detail::readPtr(comp, 0x24), 0x7c, 0u);
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u)
        return;

    botw::GuestLocal<sead::Vector3f> vel{};
    botw::abi::call<void>(0x0344a890u, comp, vel.ptr());
    const f32 vx = static_cast<f32>(vel->x);
    const f32 vz = static_cast<f32>(vel->z);
    const f32 zero_f = detail::readGlobal<f32>(0x101d86c0u);
    const f32 sq_len = std::fmaf(vx, vx, vz * vz);
    const f32 div_c = detail::readGlobal<f32>(0x101d8714u);
    f32 speed = 0.0f;
    if (sq_len > zero_f) {
        const f32 half_c = detail::readGlobal<f32>(0x101d870cu);
        const f32 three_c = detail::readGlobal<f32>(0x101d8710u);
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq_len));
        const f32 est_f = static_cast<f32>(est);
        const f32 est_sq = est_f * est_f;
        const f32 half_est = est_f * half_c;
        const f32 inv = -std::fmaf(est_sq, sq_len, -three_c) * half_est;
        speed = (inv * sq_len) / div_c;
    } else {
        speed = (zero_f * sq_len) / div_c;
    }

    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, speed);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, speed);

    u32 ang = 0u;
    if (vz == zero_f && vx == zero_f) {
        ang = 0u;
    } else if (vz < zero_f) {
        if (vx < zero_f) {
            if (vz > vx)
                ang = 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
            else
                ang = botw::abi::call<u32>(0x030ab9a0u, vx / vz) + 0x80000000u;
        } else if (-vz < vx) {
            ang = 0x40000000u + botw::abi::call<u32>(0x030ab9a0u, -(vz / vx));
        } else {
            ang = 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
        }
    } else if (vx < zero_f) {
        if (vz < -vx)
            ang = botw::abi::call<u32>(0x030ab9a0u, -(vz / vx)) - 0x40000000u;
        else
            ang = 0u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
    } else if (vz < vx) {
        ang = 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
    } else {
        ang = botw::abi::call<u32>(0x030ab9a0u, vx / vz);
    }
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, ang);
}

void PlayerSlide::loadParams_() {
    getStaticParam(&mUpKeyInvalidTime_s, "UpKeyInvalidTime");
    getStaticParam(&mFrontSlideMaxSpeedF_s, "FrontSlideMaxSpeedF");
    getStaticParam(&mBackSlideMaxSpeedF_s, "BackSlideMaxSpeedF");
    getStaticParam(&mLimitAngleDegStart_s, "LimitAngleDegStart");
    getStaticParam(&mMaxSlipSpeed_s, "MaxSlipSpeed");
    getStaticParam(&mSlipSpeedAdd_s, "SlipSpeedAdd");
    getStaticParam(&mSlipSpeedDec_s, "SlipSpeedDec");
    getStaticParam(&mEffectContTime_s, "EffectContTime");
}

bool PlayerSlide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490020u, 0x104910c0u, 0x101d8690u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8650u>>(type);
}

bool PlayerSlide::isChangeable() const {
    if (static_cast<u8>(mChangeableFlag) != 0u)
        return true;
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
    u32 res_3 = botw::abi::call<u32>(0x02de42bcu, val_2, 2u);
    return res_3 != 0u;
}

BOTW_EXPORT(0x02cd4b68, &PlayerSlide::isChangeable);
BOTW_EXPORT(0x02cd4bbc, &PlayerSlide::enter_);
BOTW_EXPORT(0x02cd4f44, &PlayerSlide::calc_);
BOTW_EXPORT(0x02cd5520, &PlayerSlide::leave_);
BOTW_EXPORT(0x02cd57cc, &PlayerSlide::loadParams_);

BOTW_EXPORT(0x02cd5bc4, &PlayerSlide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd5d04, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
