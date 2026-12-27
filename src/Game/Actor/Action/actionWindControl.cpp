// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindControl.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

struct WindActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
};
BOTW_CHECK_OFFSET(WindActorView, mName, 0x04);

} // namespace

bool WindControl::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x0362b13cu, mWindSub, heap);
    auto* actor = reinterpret_cast<WindActorView*>(detail::ptrOf(mActor));
    if (actor != nullptr) {
        botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(0x100bd258u));
        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        const char* lhs = actor->mName.cstr();
        detail::vcallAt<void>(expected.ptr(), 0x04, 0x1c);
        const char* rhs = expected->cstr();

        bool equal = (lhs == rhs);
        if (!equal) {
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 a = static_cast<u8>(lhs[i]);
                const u8 b = static_cast<u8>(rhs[i]);
                if (a != b)
                    break;
                if (a == nul) {
                    equal = true;
                    break;
                }
            }
        }
        if (equal)
            mIsLength = 1;
    }
    return true;
}

void WindControl::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxRadSpeed_s, "MaxRadSpeed");
    getStaticParam(&mRadAccel_s, "RadAccel");
    getStaticParam(&mTemperature_s, "Temperature");
    getStaticParam(&mUseEnvTemperature_s, "UseEnvTemperature");
    getStaticParam(&mIsModelControlOnly_s, "IsModelControlOnly");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

bool WindControl::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871d0u, 0x104871d4u, 0x100bd240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd220u>>(type);
}

bool WindControl::hasUpdateForPreDeleteCb() { return true; }

void WindControl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor));
    u32 val_2 = detail::readField<u32>(this, 0xa0);
    if (res_1 == 0) {
        f32 fval_3 = detail::readField<f32>(detail::ptrOf(mMaxRadSpeed_s), 0x0);
        detail::writeField<f32>(this, 0xa8, fval_3);
        const u8 gval_4 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_5 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
        if (static_cast<u32>(val_5) == static_cast<u32>(gval_4)) {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
        u8 val_6 = detail::readField<u8>(this, 0x10);
        if (val_6 != 0) {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
        botw::abi::call<void>(0x03124a4cu, detail::fieldPtr(this, 0x10), &mTargetNodeName_s);
        botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10), 0u);
        detail::writeField<f32>(this, 0x110, 0.100000001f);
        detail::writeField<f32>(this, 0x114, 1.0f);
        return;
    } else {
        detail::writeField<f32>(this, 0xa8, 0.0f);
        const u8 gval_7 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_8 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
        if (static_cast<u32>(val_8) != static_cast<u32>(gval_7)) {
            u8 val_9 = detail::readField<u8>(this, 0x10);
            if (val_9 != 0) {
                detail::writeField<f32>(this, 0x110, 0.100000001f);
                detail::writeField<f32>(this, 0x114, 1.0f);
                return;
            }
            botw::abi::call<void>(0x03124a4cu, detail::fieldPtr(this, 0x10), &mTargetNodeName_s);
            botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10),
                                  0u);
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        } else {
            detail::writeField<f32>(this, 0x110, 0.100000001f);
            detail::writeField<f32>(this, 0x114, 1.0f);
            return;
        }
    }
}

void WindControl::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0362aee8u, detail::fieldPtr(this, 0xac), 0u);
        return;
    }
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
    botw::abi::call<void>(0x0362aee8u, detail::fieldPtr(this, 0xac), 0u);
}

void WindControl::calc_() {
    const f32 cur_rad_speed = static_cast<f32>(mCurrentRadSpeed);
    const f32 max_rad_speed = detail::readField<f32>(detail::ptrOf(mMaxRadSpeed_s), 0x0);
    const f32 speed_ratio = cur_rad_speed / max_rad_speed;
    const u8 model_ctrl_only = detail::readField<u8>(detail::ptrOf(mIsModelControlOnly_s), 0x0);
    const f32 max_speed = detail::readField<f32>(detail::ptrOf(mMaxSpeed_s), 0x0);
    f32 radius = detail::readField<f32>(detail::ptrOf(mRadius_s), 0x0);
    const f32 speed_scale = detail::readGlobal<f32>(0x100bd26cu);
    const f32 zero_f = detail::readGlobal<f32>(0x100bd218u);
    const f32 wind_speed = (max_speed * speed_scale) * speed_ratio;

    if (model_ctrl_only == 0u) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        const f32 pos_x = detail::readField<f32>(actor, 0x204);
        const f32 pos_y = detail::readField<f32>(actor, 0x214);
        const f32 pos_z = detail::readField<f32>(actor, 0x224);
        actor_pos->x = pos_x;
        actor_pos->y = pos_y;
        actor_pos->z = pos_z;

        botw::GuestLocal<sead::Vector3f> actor_front;
        const f32 front_x = detail::readField<f32>(actor, 0x200);
        const f32 front_y = detail::readField<f32>(actor, 0x210);
        const f32 front_z = detail::readField<f32>(actor, 0x220);
        actor_front->x = front_x;
        actor_front->y = front_y;
        actor_front->z = front_z;

        botw::GuestLocal<std::array<u8, 0x9cu>> ray;
        botw::GuestLocal<be<u32>> ray_mask;
        *ray_mask = 15u;
        botw::abi::call<void>(0x034cc1f8u, ray->data(), 0u, ray_mask.ptr());
        botw::GuestLocal<be<u32>> ray_fields;
        *ray_fields = 15u;
        botw::abi::call<void>(0x034c9d94u, ray->data(), ray_fields.ptr());
        botw::GuestLocal<be<u32>> ray_bit0;
        *ray_bit0 = 8u;
        botw::abi::call<void>(0x034c9b4cu, ray->data(), ray_bit0.ptr());
        botw::GuestLocal<be<u32>> ray_bit1;
        *ray_bit1 = 9u;
        botw::abi::call<void>(0x034c9b4cu, ray->data(), ray_bit1.ptr());
        botw::GuestLocal<be<u32>> ray_bit2;
        *ray_bit2 = 2u;
        botw::abi::call<void>(0x034c9b4cu, ray->data(), ray_bit2.ptr());

        const f32 len_cur = static_cast<f32>(mField110);
        const f32 step_b = detail::readGlobal<f32>(0x100bd254u);
        const f32 step_a = detail::readGlobal<f32>(0x100bd270u);

        botw::GuestLocal<sead::Vector3f> ray_start;
        ray_start->x = pos_x + (front_x * len_cur);
        ray_start->y = pos_y + (front_y * len_cur);
        ray_start->z = pos_z + (front_z * len_cur);

        const f32 len_next = len_cur + step_a;
        const f32 len_end = len_next + step_b;
        mField110 = len_next;

        botw::GuestLocal<sead::Vector3f> ray_end;
        ray_end->x = pos_x + (front_x * len_end);
        ray_end->y = pos_y + (front_y * len_end);
        ray_end->z = pos_z + (front_z * len_end);

        botw::abi::call<void>(0x034c9dbcu, ray->data(), ray_start.ptr());
        botw::abi::call<void>(0x034c9dd8u, ray->data(), ray_end.ptr());

        const u32 hit_count = botw::abi::call<u32>(0x034cc2ccu, ray->data(), 0u);
        const u32 reset_len_bits = detail::readGlobal<u32>(0x100bd250u);
        if (static_cast<f32>(hit_count) == zero_f) {
            f32 clamped_len = static_cast<f32>(mField114);
            const f32 cur_len = static_cast<f32>(mField110);
            if (clamped_len < cur_len) {
                clamped_len = cur_len;
                mField114 = clamped_len;
            }
            const f32 adj_len = detail::vcallAt<f32>(this, 0x0c, 0x104, clamped_len);
            mField114 = adj_len;
            botw::abi::call<void>(0x034cc278u, ray->data(), 2u);
        } else {
            botw::GuestLocal<sead::Vector3f> hit_pos;
            botw::abi::call<void>(0x034c9f68u, ray->data(), hit_pos.ptr());
            const f32 hit_dist = botw::abi::call<f32>(0x03c6fd44u, hit_pos.ptr(), actor_pos.ptr());
            mField114 = hit_dist;
            detail::writeField<u32>(this, 0x110, reset_len_bits);
            const f32 adj_len = detail::vcallAt<f32>(this, 0x0c, 0x104, hit_dist);
            mField114 = adj_len;
            botw::abi::call<void>(0x034cc278u, ray->data(), 2u);
        }

        if (wind_speed > zero_f) {
            botw::abi::call<void>(0x0362bd1cu, mWindSub,
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                                  static_cast<f32>(mField114), radius, wind_speed);
        } else {
            botw::abi::call<void>(0x0362aee8u, mWindSub, 0u);
        }

        const f32 max_len = detail::readGlobal<f32>(0x100bd280u);
        if (!(static_cast<f32>(mField110) > max_len)) {
            detail::writeField<u32>(this, 0x110, reset_len_bits);
        }
    }

    f32 target_rad_speed = zero_f;
    if (botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor)) != 0u &&
        botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) == 0u) {
        target_rad_speed = zero_f;
    } else {
        target_rad_speed = detail::readField<f32>(detail::ptrOf(mMaxRadSpeed_s), 0x0);
    }

    const f32 rad_accel = detail::readField<f32>(detail::ptrOf(mRadAccel_s), 0x0);
    const void* vfr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const void* dt_ptr = detail::readPtr(vfr, 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0));
    const f32 dt = detail::readField<f32>(dt_ptr, 0x0);

    const u8 approached = static_cast<u8>(
        botw::abi::call<u32>(0x02034490u, &mCurrentRadSpeed, target_rad_speed, rad_accel * dt) &
        0xffu);

    if (detail::readField<u8>(this, 0x10) != 0u) {
        botw::GuestLocal<sead::Vector3f> rot_vec;
        const u32 zero_bits = detail::readGlobal<u32>(0x100bd218u);
        const u32 cur_rad_bits = detail::readField<u32>(this, 0xa8);
        detail::writeField<u32>(rot_vec.ptr(), 0x0, zero_bits);
        detail::writeField<u32>(rot_vec.ptr(), 0x4, zero_bits);
        detail::writeField<u32>(rot_vec.ptr(), 0x8, cur_rad_bits);

        botw::GuestLocal<uking::actor::Mtx34> rot_mtx;
        botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());
        botw::abi::call<void>(0x03c6fe5cu, rot_mtx.ptr(), detail::fieldPtr(this, 0x48));
    }

    if (botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor)) != 0u &&
        botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) == 0u && approached != 0u) {
        setFinished();
    }
}

BOTW_EXPORT(0x0246822c, &WindControl::init_);
BOTW_EXPORT(0x02468350, &WindControl::enter_);
BOTW_EXPORT(0x0246841c, &WindControl::calc_);
BOTW_EXPORT(0x024688f0, &WindControl::leave_);
BOTW_EXPORT(0x0246893c, &WindControl::loadParams_);

BOTW_EXPORT(0x02468b40, &WindControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02468c04, &WindControl::hasUpdateForPreDeleteCb);

} // namespace uking::action
