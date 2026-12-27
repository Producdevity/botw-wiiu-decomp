// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalward.h"

#include <array>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

void writeWardAxis(sead::Vector3f* out, u32 axis_idx) {
    u32 src_addr = 0u;
    bool negate = false;
    switch (axis_idx) {
    case 0u:
        src_addr = 0x10549ddcu;
        break;
    case 1u:
        src_addr = 0x10549de8u;
        break;
    case 2u:
        src_addr = 0x10549df4u;
        break;
    case 3u:
        src_addr = 0x10549ddcu;
        negate = true;
        break;
    case 4u:
        src_addr = 0x10549de8u;
        negate = true;
        break;
    case 5u:
        src_addr = 0x10549df4u;
        negate = true;
        break;
    default:
        return;
    }

    if (!negate) {
        detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(src_addr));
        detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(src_addr + 4u));
        detail::writeField<u32>(out, 0x8, detail::readGlobal<u32>(src_addr + 8u));
    } else {
        out->x = -detail::readGlobal<f32>(src_addr);
        out->y = -detail::readGlobal<f32>(src_addr + 4u);
        out->z = -detail::readGlobal<f32>(src_addr + 8u);
    }
}

f32 calcChemicalwardBlend() {
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const f32 delta = detail::getWorldDelta(core_id);
    const f32 factor =
        botw::abi::call<f32>(0x0202356cu, detail::readGlobal<f32>(0x1002bea0u), delta);
    return detail::readGlobal<f32>(0x1002be10u) - factor;
}

} // namespace

void Chemicalward::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);

    const u32 state = detail::readField<u32>(this, 0xf0);
    const f32 threshold = detail::readGlobal<f32>(0x1002be14u);
    const f32 timer_step = detail::readGlobal<f32>(0x1002be80u);
    void* actor = detail::ptrOf(mActor);

    if (state == 0u) {
        s16 idx0 = detail::readField<s16>(this, 0xbc);
        s16 idx1 = detail::readField<s16>(this, 0xbe);
        if (idx0 == -1 || idx1 == -1) {
            setFailed();
            idx0 = detail::readField<s16>(this, 0xbc);
            idx1 = detail::readField<s16>(this, 0xbe);
        }

        void* model_mgr = detail::readPtr(actor, 0x330);
        const u32 u_idx0 = static_cast<u32>(static_cast<s32>(idx0));
        void* entry = nullptr;
        if (u_idx0 < detail::readField<u32>(model_mgr, 0x1c)) {
            void* arr = detail::readPtr(model_mgr, 0x24);
            entry = detail::readPtr(arr, static_cast<s32>(u_idx0 * 4u));
        }

        void* bone_obj = detail::readPtr(entry, 0);
        botw::GuestLocal<std::array<be<u32>, 12>> bone_mtx;
        detail::vcallAt<void>(bone_obj, 0x74, 0x74, bone_mtx.ptr(), static_cast<s32>(idx1));

        const void* target_pos = detail::ptrOf(mTargetPos_d);
        const f32 mtx_x = detail::readField<f32>(bone_mtx.ptr(), 0x0c);
        const f32 mtx_y = detail::readField<f32>(bone_mtx.ptr(), 0x1c);
        const f32 mtx_z = detail::readField<f32>(bone_mtx.ptr(), 0x2c);

        f32 dir_x = -(mtx_x - detail::readField<f32>(target_pos, 0x0));
        f32 dir_y = -(mtx_y - detail::readField<f32>(target_pos, 0x4));
        f32 dir_z = -(mtx_z - detail::readField<f32>(target_pos, 0x8));

        f32 dir_x_sq = dir_x * dir_x;
        f32 dir_z_sq = dir_z * dir_z;
        const f32 sq_len = std::fmaf(dir_y, dir_y, dir_x_sq) + dir_z_sq;
        if (sq_len > threshold) {
            const f32 inv = detail::invSqrt(sq_len);
            dir_x *= inv;
            dir_y *= inv;
            dir_z *= inv;
            dir_x_sq = dir_x * dir_x;
            dir_z_sq = dir_z * dir_z;
        }

        const f32 xz_sq = dir_x_sq + dir_z_sq;
        const f32 xz_len =
            (xz_sq > threshold) ? (detail::invSqrt(xz_sq) * xz_sq) : (threshold * xz_sq);
        const f32 pitch = botw::abi::call<f32>(0x02022574u, dir_y, xz_len);

        const u32 axis_idx = detail::readField<u32>(detail::ptrOf(mNodeAxisIdx_s), 0);
        botw::GuestLocal<sead::Vector3f> axis_vec;
        writeWardAxis(axis_vec.ptr(), axis_idx);

        const f32 goal_angle = pitch + detail::readGlobal<f32>(0x1002be9cu);
        const f32 blend = calcChemicalwardBlend();
        const f32 cur_angle = detail::readField<f32>(this, 0x100);
        const f32 next_angle = std::fmaf(goal_angle - cur_angle, blend, cur_angle);
        detail::writeField<f32>(this, 0x100, next_angle);
        botw::abi::call<void>(0x02017804u, detail::fieldPtr(this, 0xc0), axis_vec.ptr(),
                              next_angle);

        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xf4), timer_step);
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xf8), timer_step);
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xfc), timer_step);

        bool enter_state1 = false;
        if (!(detail::readField<f32>(this, 0xfc) > threshold) &&
            botw::abi::call<u32>(0x02142a84u, this) == 0u) {
            enter_state1 = true;
        } else if (!(detail::readField<f32>(this, 0xf8) > threshold) &&
                   botw::abi::call<u32>(0x02142a84u, this) != 0u) {
            enter_state1 = true;
        } else if (!(detail::readField<f32>(this, 0xf4) > threshold) &&
                   botw::abi::call<u32>(0x02142b04u, this) == 0u) {
            enter_state1 = true;
        }

        if (!enter_state1) {
            botw::GuestLocal<sead::Vector3f> flat_diff;
            flat_diff->x =
                detail::readField<f32>(target_pos, 0x0) - detail::readField<f32>(actor, 0x204);
            flat_diff->y = threshold;
            flat_diff->z =
                detail::readField<f32>(target_pos, 0x8) - detail::readField<f32>(actor, 0x224);
            const f32 flat_sq = std::fmaf(flat_diff->x, flat_diff->x, flat_diff->z * flat_diff->z);
            if (flat_sq > threshold) {
                const f32 inv = detail::invSqrt(flat_sq);
                flat_diff->x *= inv;
                flat_diff->z *= inv;
            }
            if (botw::abi::call<u32>(0x02142b7cu, this) == 0u) {
                enter_state1 = true;
            } else {
                const f32 dot = std::fmaf(flat_diff->z, detail::readField<f32>(actor, 0x220),
                                          flat_diff->x * detail::readField<f32>(actor, 0x200) +
                                              flat_diff->y * detail::readField<f32>(actor, 0x210));
                const f32 min_dot = botw::abi::call<f32>(
                    0x0205495cu, detail::readField<f32>(detail::ptrOf(mTiredAngle_s), 0));
                if (dot < min_dot)
                    enter_state1 = true;
            }
        }

        if (enter_state1) {
            detail::writeField<u32>(this, 0xf0, 1u);
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1002bea8u), 0u, 0u, 0u,
                                  timer_step);
            detail::writeField<f32>(this, 0xf4, detail::readGlobal<f32>(0x1002bea4u));
        }

        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(this, 0xc0),
                              detail::fieldPtr(this, 0x80));
        return;
    }

    if (state == 1u) {
        const f32 blend = calcChemicalwardBlend();
        botw::abi::call<void>(0x02054accu, detail::fieldPtr(this, 0xc0),
                              detail::fieldPtr(this, 0xc0), detail::globalPtr(0x10549864u), blend);
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xf4), timer_step);
        if (detail::readField<f32>(this, 0xf4) < threshold) {
            if (botw::abi::call<u32>(0x02142a84u, this) != 0u)
                setFinished();
            else
                setFailed();
        }
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(this, 0xc0),
                              detail::fieldPtr(this, 0x80));
        return;
    }

    botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(this, 0xc0), detail::fieldPtr(this, 0x80));
}

void Chemicalward::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNodeAxisIdx_s, "NodeAxisIdx");
    getStaticParam(&mStableTime_s, "StableTime");
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mTiredRadius_s, "TiredRadius");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mNodeName_s, "NodeName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool Chemicalward::init_(sead::Heap* heap) { return true; }

bool Chemicalward::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c7cu, 0x10487c78u, 0x1002be60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002be50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002be40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002be30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002be20u>>(type);
}

bool Chemicalward::isChangeable() const { return false; }

void Chemicalward::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                          detail::fieldPtr(this, 0x80));
    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x48));
}

BOTW_EXPORT(0x02142da8, &Chemicalward::calc_);
BOTW_EXPORT(0x0214350c, &Chemicalward::leave_);
BOTW_EXPORT(0x02143554, &Chemicalward::loadParams_);

BOTW_EXPORT(0x02142940, &Chemicalward::init_);
BOTW_EXPORT(0x02143d74, &Chemicalward::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02143eb4, &Chemicalward::isChangeable);

} // namespace uking::action
