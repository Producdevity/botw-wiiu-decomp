// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct HorseWaitActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel;
};
BOTW_CHECK_OFFSET(HorseWaitActorView, mModel, 0x394);

struct HorseUnitView {
    BOTW_PAD(0x00, 0x08);
    u8 mCtrl[0x05];
    u8 mPrevGear;
    BOTW_PAD(0x0e, 0x01);
    u8 mCurrentGear;
};
BOTW_CHECK_OFFSET(HorseUnitView, mCtrl, 0x08);
BOTW_CHECK_OFFSET(HorseUnitView, mPrevGear, 0x0d);
BOTW_CHECK_OFFSET(HorseUnitView, mCurrentGear, 0x0f);

void copyWordsRaw(void* dst, const void* src, u32 count) {
    auto* d = static_cast<u8*>(dst);
    const auto* s = static_cast<const u8*>(src);
    for (u32 i = 0; i < count; ++i) {
        u32 word = 0u;
        std::memcpy(&word, s + i * 4u, 4u);
        std::memcpy(d + i * 4u, &word, 4u);
    }
}

f32 getHorseWaitDelta() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x0434c300u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* frame_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(frame_ptr, 0);
}

const void* resolveGearSpeedPtr(const void* horse_unit, u32 gear_idx, u32 slot_idx) {
    void* gear_table = detail::readPtr(horse_unit, 0xf4);
    if (gear_idx == 0u || gear_table == nullptr)
        return detail::globalPtr(0x1054d580u);
    if (static_cast<s32>(slot_idx) >= detail::readField<s32>(horse_unit, 0xf8))
        slot_idx = 0u;
    const s32 entry_off = static_cast<s32>(slot_idx * 0x20u + gear_idx * 8u) - 4;
    return detail::fieldPtr(gear_table, entry_off);
}

void writeRigidFloatFlag(void* rigid, void* lock, s32 float_off, f32 value, u32 flag_bit) {
    botw::abi::call<void>(0x030bb668u, lock);
    detail::writeField<f32>(rigid, float_off, value);
    detail::writeField<u32>(rigid, 0x1d4, detail::readField<u32>(rigid, 0x1d4) | flag_bit);
    botw::abi::call<void>(0x030bb69cu, lock);
}

} // namespace

bool HorseWaitAction::isFinished() {
    auto* actor = reinterpret_cast<HorseWaitActorView*>(detail::ptrOf(mActor));
    auto* cur =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::ptrOf(actor->mModel), 0u, 0u);
    auto* wait_str = reinterpret_cast<sead::SafeString*>(detail::globalPtr(0x1054d5e8u));
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    const char* lhs = wait_str->cstr();
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* rhs = cur->cstr();

    bool is_wait = (lhs == rhs);
    if (!is_wait) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = static_cast<u8>(lhs[i]);
            const u8 b = static_cast<u8>(rhs[i]);
            if (a != b)
                break;
            if (a == nul) {
                is_wait = true;
                break;
            }
        }
    }

    if (mFlags.isOn(Flag_Finished))
        return true;
    if (!is_wait)
        return false;
    return botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0;
}

bool HorseWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x102a95f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a95d8u>>(type);
}

bool HorseWaitAction::init_(sead::Heap*) { return true; }

void HorseWaitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.setDirect(mFlags.getDirect() | 0x4u);
    auto* horse_unit = detail::vcallAt<HorseUnitView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!horse_unit) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    botw::abi::call<void>(0x032ffb74u, horse_unit->mCtrl);

    const f32 smooth_stop_frames = static_cast<f32>(*mSmoothStopFrames_s);
    if (smooth_stop_frames > 0.0f) {
        f32 out_frames = smooth_stop_frames;
        const u32 cur_gear = horse_unit->mCurrentGear;
        if (cur_gear == 3u || cur_gear == 4u) {
            const f32 frames_gear3 = static_cast<f32>(*mSmoothStopFramesGear3_s);
            const s32 use_gear = static_cast<s32>(*mUseGearType_s);
            if (frames_gear3 > 0.0f) {
                botw::GuestLocal<be<s32>> use_gear_arg{use_gear};
                botw::GuestLocal<be<s32>> target_gear{3};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
                out_frames = static_cast<f32>(*mSmoothStopFramesGear3_s);
            } else {
                botw::GuestLocal<be<s32>> use_gear_arg{use_gear};
                botw::GuestLocal<be<s32>> target_gear{2};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
            }
        } else if (cur_gear == 2u) {
            botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
            botw::GuestLocal<be<s32>> target_gear{1};
            botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(), target_gear.ptr());
        } else if (cur_gear == 1u) {
            if (static_cast<bool>(*mIsLight_s)) {
                botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                      detail::globalPtr(0x1054d708u), 0u);
            } else {
                botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
                botw::GuestLocal<be<s32>> target_gear{0};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
            }
        } else {
            bool did_courbette = false;
            if (static_cast<bool>(*mIsCourbetteEnabled_s)) {
                u32 gear = cur_gear;
                if (gear == 0u)
                    gear = horse_unit->mPrevGear;
                if (gear >= 3u) {
                    botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                          detail::globalPtr(0x1054d620u), 0u);
                    did_courbette = true;
                }
            }
            if (!did_courbette) {
                if (static_cast<bool>(*mIsLight_s)) {
                    botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                          detail::globalPtr(0x1054d708u), 0u);
                } else {
                    botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
                    botw::GuestLocal<be<s32>> target_gear{0};
                    botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                          target_gear.ptr());
                }
            }
        }
        mSmoothStopFrames = out_frames;
        mSmoothStopCounter = 0.0f;
        mIsSmoothStopDone = false;
    } else {
        if (static_cast<bool>(*mIsLight_s)) {
            botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl, detail::globalPtr(0x1054d708u),
                                  0u);
        } else {
            botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
            botw::GuestLocal<be<s32>> target_gear{0};
            botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(), target_gear.ptr());
        }
        mSmoothStopCounter = 0.0f;
        mIsSmoothStopDone = false;
    }
}

void HorseWaitAction::calc_() {
    auto* horse_unit = detail::vcallAt<HorseUnitView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!horse_unit) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* model = detail::readPtr(actor, 0x394);
    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    const f32 c_zero = detail::readGlobal<f32>(0x102a9608u);
    botw::abi::call<void>(0x03713060u, model, 1u, 0u, c_zero);
    botw::abi::call<void>(0x03713060u, model, 2u, 0u, c_zero);
    botw::abi::call<void>(0x03713060u, model, 9u, 0u, c_zero);
    if (motion_ctrl != nullptr)
        botw::abi::call<void>(0x03309c1cu, horse_unit, model, motion_ctrl);

    if ((detail::readField<u32>(horse_unit, 0x00) & 4u) != 0u)
        return;

    u32 cur_gear = detail::readField<u8>(horse_unit, 0x0f);
    const f32 c_neg_one = detail::readGlobal<f32>(0x102a960cu);
    const f32 smooth_stop_s = static_cast<f32>(*detail::ptrOf(mSmoothStopFrames_s));

    if (smooth_stop_s > c_zero) {
        if (static_cast<s32>(cur_gear) > 0 && static_cast<f32>(mSmoothStopFrames) < c_zero) {
            const s32 next_gear = static_cast<s32>(cur_gear) - 1;
            if (detail::readBool(*detail::ptrOf(mIsLight_s)) && next_gear == 0) {
                botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                      detail::globalPtr(0x1054d708u), 0u);
            } else {
                botw::GuestLocal<be<s32>> use_gear{
                    static_cast<s32>(*detail::ptrOf(mUseGearType_s))};
                botw::GuestLocal<be<s32>> target_gear{next_gear};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear.ptr(), target_gear.ptr());
            }
            cur_gear = detail::readField<u8>(horse_unit, 0x0f);
            copyWordsRaw(&mSmoothStopFrames, detail::ptrOf(mSmoothStopFrames_s), 1u);
        }

        botw::abi::call<void>(0x0379241cu, &mSmoothStopFrames, c_neg_one);
        void* rigid = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);

        if (static_cast<s32>(cur_gear) > 0 && rigid != nullptr && motion_ctrl != nullptr) {
            void* motion_pos = detail::fieldPtr(motion_ctrl, 0x34);
            u32 gear_idx = detail::readField<u8>(horse_unit, 0x0f);
            if (gear_idx == 0u)
                gear_idx = detail::readField<u8>(horse_unit, 0x0d);
            const u32 slot_idx = detail::readField<u8>(horse_unit, 0x0e);
            const void* speed_ptr = resolveGearSpeedPtr(horse_unit, gear_idx, slot_idx);
            const f32 target_speed =
                detail::readField<f32>(speed_ptr, 0) * detail::readField<f32>(horse_unit, 0xec);

            void* p1 = detail::readPtr(rigid, 0x04);
            void* p2 = detail::readPtr(p1, 0x78);
            const f32 threshold = detail::readField<f32>(p2, 0x08);
            const f32 abs_limit = detail::readGlobal<f32>(0x102a9618u);
            void* lock = detail::fieldPtr(rigid, 0x198);

            if (!(target_speed < threshold)) {
                f32 clamped = target_speed;
                if (abs_limit < std::fabs(clamped))
                    clamped = detail::readGlobal<f32>(0x102c8ce0u);
                writeRigidFloatFlag(rigid, lock, 0x274, clamped, 0x800u);
            }

            if (!(abs_limit < std::fabs(target_speed)) && target_speed >= c_zero)
                writeRigidFloatFlag(rigid, lock, 0x270, target_speed, 0x400u);

            botw::GuestLocal<sead::Vector3f> vel{};
            botw::abi::call<void>(0x030bb668u, lock);
            copyWordsRaw(vel.ptr(), detail::fieldPtr(rigid, 0x1fc), 3u);
            botw::abi::call<void>(0x030bb69cu, lock);

            botw::GuestLocal<sead::Vector3f> scaled_vel{};
            scaled_vel->x = static_cast<f32>(vel->x) * target_speed;
            scaled_vel->y = static_cast<f32>(vel->y) * target_speed;
            scaled_vel->z = static_cast<f32>(vel->z) * target_speed;
            botw::abi::call<void>(0x03467924u, rigid, scaled_vel.ptr());

            botw::GuestLocal<sead::Vector3f> dir{};
            botw::abi::call<void>(0x030bb668u, lock);
            copyWordsRaw(dir.ptr(), detail::fieldPtr(rigid, 0x1f0), 3u);
            botw::abi::call<void>(0x030bb69cu, lock);

            const f32 dx = static_cast<f32>(dir->x);
            const f32 dy = static_cast<f32>(dir->y);
            const f32 dz = static_cast<f32>(dir->z);
            const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            f32 dir_len = dir_sq;
            botw::GuestLocal<sead::Vector3f> dir_out{};
            if (dir_sq > c_zero) {
                const f32 inv = detail::invSqrt(dir_sq);
                dir_out->x = dx * inv;
                dir_out->y = dy * inv;
                dir_out->z = dz * inv;
                dir_len = dir_sq * inv;
            }

            if (dir_len < detail::readGlobal<f32>(0x102a961cu)) {
                const f32 ray_dist = (target_speed * static_cast<f32>(mSmoothStopFrames)) /
                                     detail::readGlobal<f32>(0x102a9620u);
                if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
                    detail::writeGlobal<u32>(0x10485d38u, 1u);
                    detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
                }
                const u32 qnan_bits = detail::readGlobal<u32>(0x10486b1cu);
                botw::GuestLocal<std::array<u8, 0x34>> ray_info{};
                u8* info = ray_info.ptr()->data();
                std::memcpy(info + 0x00u, &qnan_bits, 4u);
                std::memcpy(info + 0x04u, &qnan_bits, 4u);
                std::memcpy(info + 0x08u, &qnan_bits, 4u);
                detail::writeField<f32>(info, 0x0c, c_neg_one);
                copyWordsRaw(info + 0x10u, detail::globalPtr(0x10549dd0u), 3u);
                copyWordsRaw(info + 0x1cu, motion_pos, 3u);
                detail::writeField<f32>(info, 0x28, ray_dist);
                copyWordsRaw(info + 0x2cu, detail::globalPtr(0x102c8ce4u), 1u);
                detail::writeField<u8>(info, 0x30, 0xffu);

                void* world = detail::readPtr(rigid, 0x0c);
                if (world == nullptr)
                    world = detail::readGlobalPtr(0x1046fe50u);
                if (botw::abi::call<u32>(0x0347f1b4u, world, rigid, info, nullptr) != 0u) {
                    copyWordsRaw(dir_out.ptr(), motion_pos, 3u);
                } else {
                    const u32 zero_bits = std::bit_cast<u32>(c_zero);
                    std::memcpy(&dir_out->x, &zero_bits, 4u);
                    std::memcpy(&dir_out->y, &zero_bits, 4u);
                    std::memcpy(&dir_out->z, &zero_bits, 4u);
                }
            }

            botw::GuestLocal<be<u32>> arg_slot{detail::readField<u8>(horse_unit, 0x0e)};
            botw::GuestLocal<be<u32>> arg_gear{cur_gear};
            botw::GuestLocal<be<u32>> arg_one{1u};
            botw::GuestLocal<be<u32>> arg_zero{0u};
            botw::abi::call<void>(0x032e15c0u, horse_unit, arg_slot.ptr(), arg_gear.ptr(),
                                  arg_one.ptr(), dir_out.ptr(), arg_zero.ptr());

            const s32 max_gear = detail::readField<s16>(horse_unit, 0xa8);
            const s32 min_gear = detail::readField<s16>(horse_unit, 0xaa);
            const s32 base_gear =
                (max_gear > static_cast<s32>(cur_gear)) ? max_gear : static_cast<s32>(cur_gear);
            if (cur_gear != static_cast<u32>(base_gear - min_gear)) {
                const u32 prev_gear = detail::readField<u8>(horse_unit, 0x0d);
                const u32 live_gear = detail::readField<u8>(horse_unit, 0x0f);
                const bool gear_changed =
                    (prev_gear != live_gear) || (detail::readField<u8>(horse_unit, 0x0c) !=
                                                 detail::readField<u8>(horse_unit, 0x0e));
                const u32 effective_gear = (live_gear != 0u) ? live_gear : prev_gear;

                bool do_decel = true;
                if (!gear_changed) {
                    if (cur_gear == 1u) {
                        const f32 min_frames_1 =
                            static_cast<f32>(*detail::ptrOf(mSmoothStopFrames_s)) -
                            static_cast<f32>(*detail::ptrOf(mMinFramesGear1_s));
                        if (static_cast<f32>(mSmoothStopFrames) > min_frames_1)
                            do_decel = false;
                    }
                    if (do_decel && effective_gear == 2u)
                        do_decel = false;
                } else if (effective_gear == 1u) {
                    do_decel = false;
                }

                if (do_decel) {
                    botw::abi::call<void>(0x03713060u, model, 1u, 0u, c_zero);
                    if (detail::readBool(*detail::ptrOf(mIsLight_s))) {
                        botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                              detail::globalPtr(0x1054d708u), 0u);
                    } else {
                        botw::GuestLocal<be<s32>> use_gear{
                            static_cast<s32>(*detail::ptrOf(mUseGearType_s))};
                        botw::GuestLocal<be<s32>> target_gear{0};
                        botw::abi::call<void>(0x032e1190u, horse_unit, use_gear.ptr(),
                                              target_gear.ptr());
                    }
                    if (detail::readBool(*detail::ptrOf(mIsCourbetteEnabled_s)) &&
                        static_cast<s32>(effective_gear) >= 3) {
                        botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                              detail::globalPtr(0x1054d620u), 0u);
                    }
                    cur_gear = 0u;
                }
            }
        }
    }

    if (detail::readBool(mIsSmoothStopDone))
        return;
    if ((detail::readField<u32>(horse_unit, 0x00) & 0x20u) == 0u)
        return;

    f32 vx = detail::readField<f32>(horse_unit, 0xe0);
    f32 vz = detail::readField<f32>(horse_unit, 0xe8);
    const f32 len_sq = std::fmaf(vx, vx, vz * vz);
    f32 len = len_sq;
    if (len_sq > c_zero) {
        const f32 inv = detail::invSqrt(len_sq);
        vx *= inv;
        vz *= inv;
        len = len_sq * inv;
    }

    botw::GuestLocal<sead::Vector3f> turn_dir{};
    if (len == c_zero) {
        copyWordsRaw(turn_dir.ptr(), detail::globalPtr(0x10549df4u), 3u);
        if (cur_gear == 0u) {
            mIsSmoothStopDone = true;
            return;
        }
    } else {
        const f32 dt = getHorseWaitDelta();
        const f32 angle =
            (detail::readGlobal<f32>(0x102a9624u) * dt) * detail::readGlobal<f32>(0x102a9628u);
        const u64 conv = botw::abi::call<u64>(0x0421184cu, static_cast<f64>(angle));
        const u32 idx = static_cast<u32>(conv & 0xffffffffull);
        const u64 bias_bits =
            (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(idx & 0x00ffffffu);
        const f32 frac =
            static_cast<f32>(std::bit_cast<f64>(bias_bits) - detail::readGlobal<f64>(0x102a9630u)) *
            detail::readGlobal<f32>(0x102a9638u);
        const u32 table_off = (idx >> 20u) & 0xff0u;
        const f32 cos_a = std::fmaf(detail::readGlobal<f32>(0x10261374u + table_off), frac,
                                    detail::readGlobal<f32>(0x10261370u + table_off));
        const f32 sin_base = std::fmaf(detail::readGlobal<f32>(0x1026136cu + table_off), frac,
                                       detail::readGlobal<f32>(0x10261368u + table_off));
        if (vz < cos_a) {
            const f32 sign = (vx >= 0.0f) ? detail::readGlobal<f32>(0x102a963cu) : c_neg_one;
            const f32 sin_a = sign * sin_base;
            turn_dir->x = std::fmaf(cos_a, vx, -(sin_a * vz));
            turn_dir->y = c_zero;
            turn_dir->z = std::fmaf(sin_a, vx, cos_a * vz);
        } else {
            copyWordsRaw(turn_dir.ptr(), detail::globalPtr(0x10549df4u), 3u);
            if (cur_gear == 0u) {
                mIsSmoothStopDone = true;
                return;
            }
        }
    }

    const u32 slot_idx = detail::readField<u8>(horse_unit, 0x0e);
    const void* speed_ptr = resolveGearSpeedPtr(horse_unit, cur_gear, slot_idx);
    f32 scale = (detail::readField<f32>(speed_ptr, 0) * detail::readField<f32>(horse_unit, 0xec)) *
                detail::readGlobal<f32>(0x102ab480u);
    const f32 min_scale = detail::readGlobal<f32>(0x102ab484u);
    if (scale < min_scale)
        scale = min_scale;

    const f32 tx = static_cast<f32>(turn_dir->x);
    const f32 ty = static_cast<f32>(turn_dir->y);
    const f32 tz = static_cast<f32>(turn_dir->z);
    const f32 t_sq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (t_sq > c_zero) {
        const f32 inv = detail::scaledInvSqrt(t_sq, scale);
        turn_dir->x = tx * inv;
        turn_dir->y = ty * inv;
        turn_dir->z = tz * inv;
    }

    botw::GuestLocal<sead::Vector3f> world_dir{};
    botw::abi::call<void>(0x03c6fdb4u, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                          turn_dir.ptr(), world_dir.ptr());
    botw::abi::call<void>(0x032e1774u, horse_unit, world_dir.ptr(), turn_dir.ptr(), 1u);
}

void HorseWaitAction::leave_() {
    void* horse_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (horse_unit != nullptr)
        botw::abi::call<void>(0x034679dcu, horse_unit);
}

void HorseWaitAction::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mSmoothStopFrames_s, "SmoothStopFrames");
    getStaticParam(&mSmoothStopFramesGear3_s, "SmoothStopFramesGear3");
    getStaticParam(&mMinFramesGear1_s, "MinFramesGear1");
    getStaticParam(&mIsCourbetteEnabled_s, "IsCourbetteEnabled");
    getStaticParam(&mIsLight_s, "IsLight");
}

BOTW_EXPORT(0x032d47f4, &HorseWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d3604, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d3658, &HorseWaitAction::init_);
BOTW_EXPORT(0x032d3660, &HorseWaitAction::enter_);
BOTW_EXPORT(0x032d39d8, &HorseWaitAction::calc_);
BOTW_EXPORT(0x032d44a4, &HorseWaitAction::leave_);
BOTW_EXPORT(0x032d44e0, &HorseWaitAction::loadParams_);
BOTW_EXPORT(0x032d45d4, &HorseWaitAction::isFinished);

} // namespace uking::action
