// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_Rotate.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/actorHelpers.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

void DgnObj_DLC_CogWheel_Rotate::loadParams_() {
    getStaticParam(&mTargetAngularDisplPerSec_s, "TargetAngularDisplPerSec");
    getDynamicParam(&mIsRegisteredFrame_d, "IsRegisteredFrame");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mIsClockWiseRotation_m, "IsClockWiseRotation");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

bool DgnObj_DLC_CogWheel_Rotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487eacu, 0x10487ea8u, 0x100314acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003149cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003148cu>>(type);
}

void DgnObj_DLC_CogWheel_Rotate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr = detail::readGlobalPtr(0x10463748u);
    if (mgr == nullptr) {
        return;
    }

    const f32 gear_ratio = static_cast<f32>(*detail::ptrOf(mGearRatio_m));
    mInvGearRatio = (gear_ratio > 0.0f) ? (1.0f / gear_ratio) : 0.0f;
    mDirSign = detail::readBool(*detail::ptrOf(mIsClockWiseRotation_m)) ? 1.0f : -1.0f;

    auto* actor = actor::actorView(mActor);
    if (actor != nullptr) {
        mInitAxis = sead::Vector3f::ez();
        void* body = detail::ptrOf(actor->mMainBody);
        if (body != nullptr) {
            const auto* link_buf = detail::fieldPtr<const sead::Buffer<gptr<void>>>(actor, 0x3a4);
            if (link_buf != nullptr) {
                const s32 count = link_buf->size();
                for (s32 i = 0; i < count; ++i) {
                    const u32 idx = static_cast<u32>(i);
                    const gptr<void>* arr = detail::ptrOf(link_buf->mBuffer);
                    void* elem = detail::ptrOf(link_buf->isRangeValid(idx) ? arr[idx] : arr[0]);
                    if (elem != nullptr && detail::readField<u32>(elem, 0x04) == 3u) {
                        void* casted = actor::dynamicCast<
                            void, actor::RuntimeType{0x10486cacu, 0x10486fc8u, 0x100314bcu}, 0x78>(
                            elem);
                        if (casted != nullptr) {
                            botw::GuestLocal<sead::Vector3f> pos{};
                            botw::abi::call<void>(0x0345d790u, pos.ptr(), casted);
                            mInitAxis.z = pos->z;
                            mInitAxis.y = pos->y;
                            mInitAxis.x = pos->x;
                        }
                    }
                }
            }

            botw::GuestLocal<sead::Quatf> init_q{};
            botw::abi::call<void>(0x03489670u, init_q.ptr(), body);
            mInitQuat.x = init_q->x;
            mInitQuat.y = init_q->y;
            mInitQuat.z = init_q->z;
            mInitQuat.w = init_q->w;

            botw::GuestLocal<sead::Quatf> inv_q{};
            botw::abi::call<void>(0x03c6fc24u, &mInitQuat, inv_q.ptr());
            mInvInitQuat.x = inv_q->x;
            mInvInitQuat.y = inv_q->y;
            mInvInitQuat.z = inv_q->z;
            mInvInitQuat.w = inv_q->w;

            botw::abi::call<void>(0x03489294u, body, static_cast<u32>(mBodyGroup));

            botw::GuestLocal<sead::Vector3f> zero_vec{};
            zero_vec->x = 0.0f;
            zero_vec->y = 0.0f;
            zero_vec->z = 0.0f;
#if BOTW_GUEST_LAYOUT
            const f32 eps = detail::readGlobal<f32>(0x100314e0u);
#else
            const f32 eps = 1.1920928955078125e-07f;
#endif
            botw::abi::call<void>(0x03489868u, body, zero_vec.ptr(), eps);

            const u32 body_flags = detail::readField<u32>(body, 0x50);
            mHasDynamicMotionFlag = ((body_flags >> 25u) & 1u) == 0u ? 1u : 0u;
            botw::abi::call<void>(0x0348e0e0u, body, 0u);
            mStartTime = detail::readField<f32>(mgr, 0xa74);
        }
    }

    mFrameCount = 0;
}

void DgnObj_DLC_CogWheel_Rotate::calc_() {
    void* mgr = detail::readGlobalPtr(0x10463748u);
    if (mgr == nullptr) {
        return;
    }

    detail::vcallAt<void>(this, 0x0c, 0x104);

    auto* actor = actor::actorView(mActor);
    if (actor == nullptr) {
        return;
    }
    void* body = detail::ptrOf(actor->mMainBody);
    if (body == nullptr) {
        return;
    }

    botw::GuestLocal<sead::Quatf> cur_quat{};
    botw::abi::call<void>(0x03489670u, cur_quat.ptr(), body);
    botw::GuestLocal<sead::Quatf> rel_quat{};
    botw::abi::call<void>(0x020aeda8u, rel_quat.ptr(), &mInvInitQuat, cur_quat.ptr());
    const sead::Quatf local_rel = *rel_quat;

    ksys::phys::ContactPointInfo* contact_info = nullptr;
    if (static_cast<u32>(mBodyGroup) == 0u) {
        contact_info = detail::readPtr<ksys::phys::ContactPointInfo>(body, 0x64);
    }

    const u32 flag_a7c = detail::readField<u32>(mgr, 0xa7c);
    bool update_prev_quat = false;
    f32 target_time = 0.0f;

    if (((flag_a7c >> 2u) & 1u) != 0u || static_cast<s32>(mFrameCount) < 2) {
        mPrevRelQuat = local_rel;
        mFrameCount = static_cast<s32>(mFrameCount) + 1;
        target_time = detail::readField<f32>(mgr, 0xa78);
    } else {
        const u32 slot_a = detail::readField<u32>(mgr, 0x14) ^ 1u;
        const u32 flag_a80 = detail::readField<u32>(mgr, 0xa80 + static_cast<s32>(slot_a * 4u));
        if (((flag_a80 >> 2u) & 1u) != 0u) {
            target_time = detail::readField<f32>(mgr, 0xa78);
        } else {
            bool hit = false;
            if ((flag_a7c & 1u) == 0u && contact_info != nullptr &&
                contact_info->mNumContactPoints != 0u && !contact_info->isEmpty()) {
                constexpr std::array<u32, 5> kRigidBodyTypes = {0u, 2u, 3u, 4u, 5u};
                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> it{};
                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> end{};
                contact_info->getBegin(it.ptr());
                contact_info->getEnd(end.ptr());
                while (it->mPoint != end->mPoint) {
                    const u32 body_type =
                        botw::abi::call<u32>(0x03487148u, detail::ptrOf((*(*it)).mBody));
                    bool matched = false;
                    for (u32 type : kRigidBodyTypes) {
                        if (body_type == type) {
                            matched = true;
                            break;
                        }
                    }
                    ++(*it);
                    if (matched) {
                        hit = true;
                        break;
                    }
                }
            }

            if (!hit) {
                update_prev_quat = true;
            } else {
                const void* time_mgr = detail::readGlobalPtr(0x1047c3d8u);
                const f32 dt_scale = detail::readField<f32>(time_mgr, 0x48);
                const f32 max_disp =
                    dt_scale * botw::abi::call<f32>(0x034aad30u, detail::fieldPtr(body, 0x70));

                const u32 slot_b = detail::readField<u32>(mgr, 0x18) ^ 1u;
                const u32 flag_a88 =
                    detail::readField<u32>(mgr, 0xa88 + static_cast<s32>(slot_b * 4u));
                const f32 sync_scale = detail::readField<f32>(mgr, 0xa9c);
                const f32 dir_mul = ((flag_a88 & 1u) != 0u) ? 1.0f : -1.0f;
                const f32 expected_ang = ((sync_scale * max_disp) * dir_mul) *
                                         static_cast<f32>(mDirSign) *
                                         static_cast<f32>(mInvGearRatio);

                const f32 prev_time = detail::readField<f32>(mgr, 0xa74);
                const f32 step_ang_arg =
                    (prev_time - static_cast<f32>(mStartTime)) *
                    (static_cast<f32>(mDirSign) * static_cast<f32>(mInvGearRatio));
                const f32 step_ang = botw::abi::call<f32>(0x037cd910u, step_ang_arg);

                botw::GuestLocal<sead::Quatf> step_quat{};
                botw::abi::call<void>(0x0201766cu, step_quat.ptr(), &mInitAxis, step_ang);

                botw::GuestLocal<sead::Quatf> local_rel_copy{local_rel};
                botw::GuestLocal<sead::Quatf> inv_rel{};
                botw::abi::call<void>(0x03c6fc24u, local_rel_copy.ptr(), inv_rel.ptr());
                botw::GuestLocal<sead::Quatf> inv_rel_copy{*inv_rel};
                botw::GuestLocal<sead::Quatf> delta_quat{};
                botw::abi::call<void>(0x020aeda8u, delta_quat.ptr(), inv_rel_copy.ptr(),
                                      step_quat.ptr());

                botw::GuestLocal<sead::Vector3f> delta_axis{};
                delta_axis->x = delta_quat->x;
                delta_axis->y = delta_quat->y;
                delta_axis->z = delta_quat->z;
                f32 nx = delta_axis->x;
                f32 ny = delta_axis->y;
                f32 nz = delta_axis->z;
                const f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
                if (len_sq > 0.0f) {
                    const f32 inv = detail::invSqrt(len_sq);
                    nx *= inv;
                    ny *= inv;
                    nz *= inv;
                }
                const f32 xyz_len = botw::abi::call<f32>(0x03c6fcf0u, delta_axis.ptr());
                const f32 dot_axis = std::fmaf(nz, static_cast<f32>(mInitAxis.z),
                                               nx * static_cast<f32>(mInitAxis.x) +
                                                   ny * static_cast<f32>(mInitAxis.y));
                const f32 signed_len = !(dot_axis < 0.0f) ? xyz_len : -xyz_len;
                const f32 half_ang =
                    botw::abi::call<f32>(0x02022574u, signed_len, static_cast<f32>(delta_quat->w));
                const f32 delta_ang = botw::abi::call<f32>(0x037cd910u, half_ang + half_ang);

                f32 brake = 0.0f;
                if (expected_ang == 0.0f) {
                    botw::abi::call<void>(0x02a19d8cu, mgr, 0.0f);
                } else {
                    f32 ratio = delta_ang / expected_ang;
                    if (ratio < 0.0f) {
                        brake = 1.0f;
                        botw::abi::call<void>(0x02a19d8cu, mgr, brake);
                    } else {
                        if (ratio > 1.0f) {
                            ratio = 1.0f;
                        }
                        brake = 1.0f - ratio;
                        botw::abi::call<void>(0x02a19d8cu, mgr, brake);
                    }
                }
                if (brake > 0.0f) {
                    update_prev_quat = true;
                }
            }
            if (update_prev_quat) {
                mPrevRelQuat = local_rel;
            }
            target_time = detail::readField<f32>(mgr, 0xa78);
        }
    }

    const f32 final_ang_arg = (target_time - static_cast<f32>(mStartTime)) *
                              (static_cast<f32>(mDirSign) * static_cast<f32>(mInvGearRatio));
    const f32 final_ang = botw::abi::call<f32>(0x037cd910u, final_ang_arg);

    botw::GuestLocal<sead::Quatf> axis_quat{};
    botw::abi::call<void>(0x0201766cu, axis_quat.ptr(), &mInitAxis, final_ang);

    botw::GuestLocal<sead::Quatf> target_quat{};
    botw::abi::call<void>(0x020aeda8u, target_quat.ptr(), &mInitQuat, axis_quat.ptr());
    botw::GuestLocal<sead::Quatf> target_quat_copy{*target_quat};

    botw::GuestLocal<sead::Vector3f> ang_vel{};
    botw::abi::call<void>(0x0348bbccu, body, ang_vel.ptr(), target_quat_copy.ptr());

    const void* time_mgr = detail::readGlobalPtr(0x1047c3d8u);
    const f32 vel_scale = detail::readField<f32>(time_mgr, 0x54);
    ang_vel->x = static_cast<f32>(ang_vel->x) * vel_scale;
    ang_vel->y = static_cast<f32>(ang_vel->y) * vel_scale;
    ang_vel->z = static_cast<f32>(ang_vel->z) * vel_scale;
    botw::abi::call<void>(0x03489868u, body, ang_vel.ptr(), 0.0f);
}

void DgnObj_DLC_CogWheel_Rotate::leave_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x7c);
    botw::abi::tail_call<void>(0x0348e0e0u, val_1, val_2);
}

BOTW_EXPORT(0x0215e1ec, &DgnObj_DLC_CogWheel_Rotate::enter_);
BOTW_EXPORT(0x0215e474, &DgnObj_DLC_CogWheel_Rotate::calc_);
BOTW_EXPORT(0x0215ea98, &DgnObj_DLC_CogWheel_Rotate::leave_);
BOTW_EXPORT(0x0215eabc, &DgnObj_DLC_CogWheel_Rotate::loadParams_);

BOTW_EXPORT(0x0215e124, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215efa8, &DgnObj_DLC_CogWheel_Rotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
