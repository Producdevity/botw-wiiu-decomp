// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyMoveImpulse.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ApplyMoveImpulse::loadParams_() {
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
}

bool ApplyMoveImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487608u, 0x10487604u, 0x1001b374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b354u>>(type);
}

void ApplyMoveImpulse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x19, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
    mFlags.set(Flag_Changeable);
}

void ApplyMoveImpulse::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* phys = detail::readPtr(actor, 0xf4);
    if (phys == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> vel_a{};
    botw::GuestLocal<sead::Vector3f> vel_b{};
    botw::abi::call<void>(0x03488aecu, phys, vel_a.ptr());
    botw::abi::call<void>(0x03488b8cu, phys, vel_b.ptr());
    const f32 len_a = botw::abi::call<f32>(0x03c6fcf0u, vel_a.ptr());
    const f32 len_b = botw::abi::call<f32>(0x03c6fcf0u, vel_b.ptr());
    const f32 speed_thresh = detail::readGlobal<f32>(0x1001b394u);
    const bool is_slow = !(len_a > speed_thresh) && !(len_b > speed_thresh);

    botw::GuestLocal<std::array<u8, 0x0cu>> actor_access{};
    botw::GuestLocal<sead::Vector3f> vec_1{};
    botw::GuestLocal<sead::Vector3f> vec_2{};
    const u32 zero_x = detail::readGlobal<u32>(0x10549dd0u);
    const u32 zero_y = detail::readGlobal<u32>(0x10549dd4u);
    const u32 zero_z = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(vec_1.ptr(), 0x0, zero_x);
    detail::writeField<u32>(vec_1.ptr(), 0x4, zero_y);
    detail::writeField<u32>(vec_1.ptr(), 0x8, zero_z);
    detail::writeField<u32>(vec_2.ptr(), 0x0, zero_x);
    detail::writeField<u32>(vec_2.ptr(), 0x4, zero_y);
    detail::writeField<u32>(vec_2.ptr(), 0x8, zero_z);

    void* sub64 = detail::readPtr(phys, 0x64);
    void* found_actor_b = nullptr;
    u32 found_flag = 0u;
    if (sub64 != nullptr && detail::readPtr(sub64, 0x8) != nullptr) {
        void* sub64_8 = detail::readPtr(sub64, 0x8);
        void* sub64_34 = detail::fieldPtr(sub64, 0x34);
        botw::GuestLocal<std::array<u8, 0x0cu>> iter_chk{};
        botw::abi::call<void>(0x034cefacu, iter_chk.ptr(), sub64_34, sub64_8);
        if (detail::readField<u32>(iter_chk.ptr(), 0x0) !=
            detail::readField<u32>(iter_chk.ptr(), 0x8)) {
            botw::GuestLocal<std::array<u8, 0x0cu>> iter_cur{};
            botw::GuestLocal<std::array<u8, 0x60u>> iter_end{};
            botw::abi::call<void>(0x034cefacu, iter_cur.ptr(), sub64_34, sub64_8);
            botw::abi::call<void>(0x034cf0b4u, iter_end.ptr(), sub64_34, sub64_8, 1u);
            u32 cur_ea = detail::readField<u32>(iter_cur.ptr(), 0x0);
            const u32 end_ea = detail::readField<u32>(iter_end.ptr(), 0x0);
            while (cur_ea != end_ea) {
                void* elem = detail::readPtr(detail::readPtr(detail::globalPtr(cur_ea), 0x0), 0x4);
                if (elem != nullptr && botw::abi::call<u32>(0x0348609cu, elem) != 1u) {
                    void* obj60 = detail::readPtr(elem, 0x60);
                    if (detail::readGlobal<u32>(0x10485e9cu) == 0u) {
                        detail::writeGlobal<u32>(0x10485e9cu, 1u);
                        detail::writeGlobal<u32>(0x10486518u, 0x1001b384u);
                    }
                    if (obj60 != nullptr &&
                        detail::vcallAt<u32>(obj60, 0x0, 0x0c,
                                             botw::global_ptr_at<u8, 0x10486518u>()) != 0u &&
                        obj60 != nullptr) {
                        botw::abi::call<void>(0x0312a6e4u, obj60, actor_access.ptr());
                        if (detail::readPtr(actor_access.ptr(), 0x4) != nullptr) {
                            found_actor_b = botw::abi::call<void*>(0x03393850u, actor_access.ptr());
                            if (found_actor_b != nullptr) {
                                found_flag = botw::abi::call<u32>(0x02d3ef30u, actor_access.ptr());
                                botw::GuestLocal<sead::Vector3f> contact_pos{};
                                botw::abi::call<void>(0x034cf324u, contact_pos.ptr(),
                                                      iter_cur.ptr(), 0u);
                                detail::writeField<u32>(
                                    vec_1.ptr(), 0x0,
                                    detail::readField<u32>(contact_pos.ptr(), 0x0));
                                detail::writeField<u32>(
                                    vec_1.ptr(), 0x4,
                                    detail::readField<u32>(contact_pos.ptr(), 0x4));
                                detail::writeField<u32>(
                                    vec_1.ptr(), 0x8,
                                    detail::readField<u32>(contact_pos.ptr(), 0x8));
                                botw::abi::call<void>(0x034899ccu, elem, vec_2.ptr(), vec_1.ptr());
                                break;
                            }
                        }
                    }
                }
                const u32 inner_end = detail::readField<u32>(iter_cur.ptr(), 0x8);
                do {
                    cur_ea += 4u;
                    detail::writeField<u32>(iter_cur.ptr(), 0x0, cur_ea);
                    if (cur_ea == inner_end)
                        break;
                } while (
                    (detail::readField<u8>(detail::readPtr(detail::globalPtr(cur_ea), 0x0), 0x44) &
                     1u) != 0u);
            }
        }
    }

    if (!is_slow || found_actor_b == nullptr || found_flag == 0u) {
        if (is_slow)
            detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
        botw::abi::call<void>(0x031f9d70u, actor_access.ptr(), 2u);
        return;
    }

    if (detail::readField<u8>(this, 0x18) != 0u) {
        botw::abi::call<void>(0x031f9d70u, actor_access.ptr(), 2u);
        return;
    }
    detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));

    botw::GuestLocal<std::array<f32, 9>> rot_mtx{};
    detail::writeField<u32>(rot_mtx.ptr(), 0x00, detail::readField<u32>(actor, 0x1f8));
    detail::writeField<u32>(rot_mtx.ptr(), 0x04, detail::readField<u32>(actor, 0x1fc));
    detail::writeField<u32>(rot_mtx.ptr(), 0x08, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(rot_mtx.ptr(), 0x0c, detail::readField<u32>(actor, 0x208));
    detail::writeField<u32>(rot_mtx.ptr(), 0x10, detail::readField<u32>(actor, 0x20c));
    detail::writeField<u32>(rot_mtx.ptr(), 0x14, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(rot_mtx.ptr(), 0x18, detail::readField<u32>(actor, 0x218));
    detail::writeField<u32>(rot_mtx.ptr(), 0x1c, detail::readField<u32>(actor, 0x21c));
    detail::writeField<u32>(rot_mtx.ptr(), 0x20, detail::readField<u32>(actor, 0x220));

    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<std::array<f32, 9>> inv_mtx{};
    botw::abi::call<u32>(0x020dbe78u, inv_mtx.ptr(), rot_mtx.ptr());

    const f32 dx = pos_x - static_cast<f32>(vec_1->x);
    const f32 dy = pos_y - static_cast<f32>(vec_1->y);
    const f32 dz = pos_z - static_cast<f32>(vec_1->z);

    const f32 m00 = detail::readField<f32>(inv_mtx.ptr(), 0x00);
    const f32 m01 = detail::readField<f32>(inv_mtx.ptr(), 0x04);
    const f32 m02 = detail::readField<f32>(inv_mtx.ptr(), 0x08);
    const f32 m20 = detail::readField<f32>(inv_mtx.ptr(), 0x18);
    const f32 m21 = detail::readField<f32>(inv_mtx.ptr(), 0x1c);
    const f32 m22 = detail::readField<f32>(inv_mtx.ptr(), 0x20);

    const f32 rel_x = std::fmaf(m02, dz, std::fmaf(m00, dx, m01 * dy));
    const f32 rel_z = std::fmaf(m22, dz, std::fmaf(m20, dx, m21 * dy));

    const f32 zero = detail::readGlobal<f32>(0x1001b34cu);
    const f32 r00 = detail::readField<f32>(rot_mtx.ptr(), 0x00);
    const f32 r01 = detail::readField<f32>(rot_mtx.ptr(), 0x04);
    const f32 r02 = detail::readField<f32>(rot_mtx.ptr(), 0x08);
    const f32 r10 = detail::readField<f32>(rot_mtx.ptr(), 0x0c);
    const f32 r11 = detail::readField<f32>(rot_mtx.ptr(), 0x10);
    const f32 r12 = detail::readField<f32>(rot_mtx.ptr(), 0x14);
    const f32 r20 = detail::readField<f32>(rot_mtx.ptr(), 0x18);
    const f32 r21 = detail::readField<f32>(rot_mtx.ptr(), 0x1c);
    const f32 r22 = detail::readField<f32>(rot_mtx.ptr(), 0x20);

    f32 world_x = std::fmaf(r02, rel_z, std::fmaf(r00, rel_x, r01 * zero));
    f32 world_y = std::fmaf(r12, rel_z, std::fmaf(r10, rel_x, r11 * zero));
    f32 world_z = std::fmaf(r22, rel_z, std::fmaf(r20, rel_x, r21 * zero));

    const f32 sq_len = std::fmaf(world_z, world_z, std::fmaf(world_x, world_x, world_y * world_y));
    if (sq_len > zero) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq_len));
        const f32 est_sq = static_cast<f32>(est * est);
        const f32 half_est =
            static_cast<f32>(est * static_cast<f64>(detail::readGlobal<f32>(0x1001b398u)));
        const f32 inv_len =
            std::fmaf(-est_sq, sq_len, detail::readGlobal<f32>(0x1001b39cu)) * half_est;
        world_x *= inv_len;
        world_y *= inv_len;
        world_z *= inv_len;
    }

    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = world_x;
    dir->y = world_y;
    dir->z = world_z;

    botw::GuestLocal<sead::Vector3f> torque_dir{};
    botw::abi::call<void>(0x02957258u, torque_dir.ptr(), phys, dir.ptr());

    const f32 mass = botw::abi::call<f32>(0x0348cd20u, phys);
    const f32 imp_rate = detail::readField<f32>(detail::ptrOf(mFellImpRate_s), 0x0);
    const f32 rot_rate = detail::readField<f32>(detail::ptrOf(mFellRotRate_s), 0x0);

    botw::GuestLocal<sead::Vector3f> imp_vec{};
    imp_vec->x = (world_x * mass) * imp_rate;
    imp_vec->y = (world_y * mass) * imp_rate;
    imp_vec->z = (world_z * mass) * imp_rate;

    botw::GuestLocal<sead::Vector3f> rot_vec{};
    rot_vec->x = (static_cast<f32>(torque_dir->x) * mass) * rot_rate;
    rot_vec->y = (static_cast<f32>(torque_dir->y) * mass) * rot_rate;
    rot_vec->z = (static_cast<f32>(torque_dir->z) * mass) * rot_rate;

    botw::abi::call<void>(0x0348ca28u, phys, imp_vec.ptr());
    botw::abi::call<void>(0x0348cb10u, phys, rot_vec.ptr());
    botw::abi::call<void>(0x031f9d70u, actor_access.ptr(), 2u);
}

BOTW_EXPORT(0x020db4d0, &ApplyMoveImpulse::enter_);
BOTW_EXPORT(0x020db474, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020db4ec, &ApplyMoveImpulse::calc_);
BOTW_EXPORT(0x020dba80, &ApplyMoveImpulse::loadParams_);
BOTW_EXPORT(0x020dbdbc, &ApplyMoveImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
