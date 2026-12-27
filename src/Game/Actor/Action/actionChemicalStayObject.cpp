// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalStayObject.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "random/seadRandom.h"

namespace uking::action {

namespace {

struct ChemicalStayMtx33 {
    be<f32> m[3][3];
};
BOTW_CHECK_SIZE(ChemicalStayMtx33, 0x24);

struct ChemicalStayMtx34 {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(ChemicalStayMtx34, 0x30);

} // namespace

ChemicalStayObject* ChemicalStayObject::construct(ChemicalStayObject* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ChemicalStayObject*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);

    for (s32 off = 0x40; off < 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_b98 = detail::readGlobal<u32>(0x1002bb98u);
    const u32 f_b44 = detail::readGlobal<u32>(0x1002bb44u);
    detail::writeField<u32>(self, 0x50, f_b98);
    detail::writeField<u32>(self, 0x54, f_b44);
    detail::writeField<u8>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, f_b98);
    detail::writeField<u32>(self, 0x60, f_b98);
    detail::writeField<u32>(self, 0x64, f_b98);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u8>(self, 0x70, 0u);

    for (s32 off = 0x80; off <= 0x98; off += 12) {
        detail::writeField<u32>(self, off, f_b98);
        detail::writeField<u32>(self, off + 4, f_b98);
        detail::writeField<u32>(self, off + 8, f_b98);
    }

    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x114));
    detail::writeField<u32>(self, 0x120, 0u);
    detail::writeField<u32>(self, 0x124, 0u);
    return self;
}

void ChemicalStayObject::destroy(ChemicalStayObject* self, u32 flags) {
    if (!self)
        return;

    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);
    u32 buf_ea = detail::readField<u32>(self, 0x124);
    if (buf_ea != 0u) {
        s32 count = detail::readField<s32>(self, 0x120);
        for (s32 i = 0; i < count; ++i) {
            const u32 idx = static_cast<u32>(i);
            const u32 elem_ea = buf_ea + (idx < static_cast<u32>(count) ? idx * 0xcu : 0u);
            if (botw::abi::call<u32>(0x0378da88u, detail::globalPtr(elem_ea)) != 0u) {
                botw::GuestLocal<detail::LocalStorage<0xc>> acc{};
                const u32 cur_buf = detail::readField<u32>(self, 0x124);
                const u32 cur_cnt = detail::readField<u32>(self, 0x120);
                const u32 cur_elem = cur_buf + (idx < cur_cnt ? idx * 0xcu : 0u);
                const s32 actor_id = detail::readGuest<s32>(cur_elem + 4u);
                u32 acc_res = 0u;
                if (actor_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
                    acc_res = botw::abi::call<u32>(0x030e1054u, acc.ptr());
                } else {
                    const u32 holder = detail::readGuest<u32>(cur_elem);
                    const u8 flag_byte = detail::readGuest<u8>(cur_elem + 8u);
                    void* lock_obj = botw::abi::call<void*>(0x0378d87cu, holder);
                    void* raw_actor =
                        botw::abi::call<void*>(0x0378d8dcu, holder, actor_id, flag_byte);
                    if (raw_actor != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1002bb68u);
                        }
                        if (detail::vcallAt<u32>(raw_actor, 0xe8, 0xc,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            raw_actor = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), raw_actor);
                    }
                    if (lock_obj != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock_obj);
                    acc_res = botw::abi::call<u32>(0x030e1054u, acc.ptr());
                }
                if (acc_res == 0u)
                    botw::abi::call<void>(0x030e0984u, acc.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
            }
            count = detail::readField<s32>(self, 0x120);
            buf_ea = detail::readField<u32>(self, 0x124);
        }

        if (buf_ea != 0u) {
            for (s32 i = 0; i < count; ++i) {
                const u32 elem_ea = buf_ea + static_cast<u32>(i) * 0xcu;
                if (elem_ea != 0u) {
                    botw::abi::call<void>(0x0378da14u, detail::globalPtr(elem_ea));
                    count = detail::readField<s32>(self, 0x120);
                    buf_ea = detail::readField<u32>(self, 0x124);
                }
            }
            void* heap_mgr = botw::abi::call<void*>(
                0x030a9eb8u, detail::readGlobal<u32>(0x1046c8b0u), detail::readPtr(self, 0x124));
            detail::vcallAt<void>(heap_mgr, 0xc, 0x3c, detail::readPtr(self, 0x124));
            detail::writeField<u32>(self, 0x120, 0u);
            detail::writeField<u32>(self, 0x124, 0u);
        }
    }

    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(self, 0x114));
    botw::abi::call<void>(0x039883bcu, detail::fieldPtr(self, 0xc0), 2u);
    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(self, 0xa4));
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool ChemicalStayObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c74u, 0x10487c70u, 0x1002bb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002bb48u>>(type);
}

void ChemicalStayObject::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mCurveAng_s, "CurveAng");
    getStaticParam(&mReduceVelRate_s, "ReduceVelRate");
    getStaticParam(&mCurveAngRandomRange_s, "CurveAngRandomRange");
    getStaticParam(&mReduceVelRandomRange_s, "ReduceVelRandomRange");
    getStaticParam(&mSideAmplitude_s, "SideAmplitude");
    getStaticParam(&mIsBindToGeneratedActor_s, "IsBindToGeneratedActor");
    getStaticParam(&mIsChemicalAttack_s, "IsChemicalAttack");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mBindOffset_s, "BindOffset");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

void ChemicalStayObject::calc_() {
    const f32 bbec = detail::readGlobal<f32>(0x1002bbecu);
    const f32 zero = detail::readGlobal<f32>(0x1002bb98u);
    if (!detail::readBool(*detail::ptrOf(mIsBindToGeneratedActor_s))) {
        if (void* body = detail::readPtr(detail::ptrOf(mActor), 0xf4)) {
            botw::GuestLocal<sead::Vector3f> vel;
            botw::abi::call<void>(0x03488b40u, vel.ptr(), body);
            const f32 vx = static_cast<f32>(vel->x);
            const f32 vy = static_cast<f32>(vel->y);
            const f32 vz = static_cast<f32>(vel->z);
            f32 speed = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (speed > zero) {
                const f32 inv = detail::invSqrt(speed);
                vel->x = vx * inv;
                vel->y = vy * inv;
                vel->z = vz * inv;
                speed *= inv;
            }

            const f32 curve_ang = detail::readField<f32>(this, 0x60);
            const f32 scaled_speed = speed * detail::readField<f32>(this, 0x5c);
            const f32 bbe8 = detail::readGlobal<f32>(0x1002bbe8u);
            if (bbe8 > curve_ang || curve_ang > bbec) {
                botw::GuestLocal<ChemicalStayMtx33> rot_mtx;
                botw::abi::call<void>(0x0203d528u, rot_mtx.ptr(), detail::globalPtr(0x10549de8u),
                                      curve_ang);
                const f32 ux = static_cast<f32>(vel->x);
                const f32 uy = static_cast<f32>(vel->y);
                const f32 uz = static_cast<f32>(vel->z);
                const f32 m00 = static_cast<f32>(rot_mtx->m[0][0]);
                const f32 m01 = static_cast<f32>(rot_mtx->m[0][1]);
                const f32 m02 = static_cast<f32>(rot_mtx->m[0][2]);
                const f32 m10 = static_cast<f32>(rot_mtx->m[1][0]);
                const f32 m11 = static_cast<f32>(rot_mtx->m[1][1]);
                const f32 m12 = static_cast<f32>(rot_mtx->m[1][2]);
                const f32 m20 = static_cast<f32>(rot_mtx->m[2][0]);
                const f32 m21 = static_cast<f32>(rot_mtx->m[2][1]);
                const f32 m22 = static_cast<f32>(rot_mtx->m[2][2]);

                vel->x = std::fmaf(m02, uz, std::fmaf(m00, ux, m01 * uy));
                vel->y = std::fmaf(m12, uz, std::fmaf(m10, ux, m11 * uy));
                vel->z = std::fmaf(m22, uz, std::fmaf(m20, ux, m21 * uy));
            }
            vel->x = static_cast<f32>(vel->x) * scaled_speed;
            vel->y = static_cast<f32>(vel->y) * scaled_speed;
            vel->z = static_cast<f32>(vel->z) * scaled_speed;

            const f32 side_amp = static_cast<f32>(*detail::ptrOf(mSideAmplitude_s));
            if (bbe8 > side_amp || side_amp > bbec) {
                void* actor = detail::ptrOf(mActor);
                f32 fx = detail::readField<f32>(actor, 0x200);
                f32 fy = detail::readField<f32>(actor, 0x210);
                f32 fz = detail::readField<f32>(actor, 0x220);
                const f32 fsq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
                if (fsq > zero) {
                    const f32 inv_f = detail::invSqrt(fsq);
                    fx *= inv_f;
                    fy *= inv_f;
                    fz *= inv_f;
                }
                botw::GuestLocal<sead::Vector3f> fwd;
                fwd->x = fx;
                fwd->y = fy;
                fwd->z = fz;
                botw::GuestLocal<sead::Vector3f> cross;
                botw::abi::call<void>(0x03c6fc8cu, fwd.ptr(), detail::globalPtr(0x10549de8u),
                                      cross.ptr());

                f32 cx = static_cast<f32>(cross->x);
                f32 cy = static_cast<f32>(cross->y);
                f32 cz = static_cast<f32>(cross->z);
                const f32 csq = std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy));
                if (csq > zero) {
                    const f32 inv_c = detail::invSqrt(csq);
                    cx *= inv_c;
                    cy *= inv_c;
                    cz *= inv_c;
                }
                const f32 sin_val =
                    botw::abi::call<f32>(0x02034470u, detail::readField<f32>(this, 0x8c));
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x8c));
                const f32 amp = static_cast<f32>(*detail::ptrOf(mSideAmplitude_s));
                const f32 sx = (cx * sin_val) * amp;
                const f32 sy = (cy * sin_val) * amp;
                const f32 sz = (cz * sin_val) * amp;
                vel->x = static_cast<f32>(vel->x) + sx;
                vel->y = static_cast<f32>(vel->y) + sy;
                vel->z = static_cast<f32>(vel->z) + sz;
            }
            botw::abi::call<void>(0x03489708u, body, vel.ptr(), bbec);
        }
    } else if (detail::readField<u8>(this, 0x58) != 0u) {
        if (botw::abi::call<s32>(0x0378da88u, detail::fieldPtr(this, 0x114)) == 0)
            setFinished();
    } else {
        void* target = botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(mActor));
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x1002bb68u);
        }
        if (target != nullptr &&
            detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            target = nullptr;
        }
        if (target != nullptr) {
            if (botw::abi::call<s32>(0x0378da88u, detail::fieldPtr(this, 0x114)) == 0)
                botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(this, 0x114), target, 0u);
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0u);
        }
        if (botw::abi::call<s32>(0x0378da88u, detail::fieldPtr(this, 0x114)) != 0) {
            botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0xa4),
                                  detail::fieldPtr(this, 0x114));
            detail::vcallAt<void>(detail::fieldPtr(this, 0xa4), 0x14, 0x54,
                                  detail::fieldPtr(this, 0xa4));
            if (static_cast<u8>(*mBindNodeName_s.cstr()) != detail::readGlobal<u8>(0x10263a00u)) {
                mBindNodeName_s.callAssureTermination();
                detail::writeField<u32>(this, 0xbc, detail::readField<u32>(&mBindNodeName_s, 0));
                detail::writeField<u16>(this, 0xc2, 0xffffu);
                detail::writeField<u16>(this, 0xc0, 0xffffu);
            }
            const void* offset = detail::ptrOf(mBindOffset_s);
            botw::GuestLocal<ChemicalStayMtx34> bind_mtx;
            for (s32 r = 0; r < 3; ++r) {
                for (s32 c = 0; c < 3; ++c) {
                    const u32 src_addr = 0x10549810u + static_cast<u32>((r * 3 + c) * 4);
                    detail::writeField<u32>(bind_mtx.ptr(), (r * 4 + c) * 4,
                                            detail::readGlobal<u32>(src_addr));
                }
                detail::writeField<u32>(bind_mtx.ptr(), (r * 4 + 3) * 4,
                                        detail::readField<u32>(offset, r * 4));
            }
            botw::abi::call<void>(0x03c6fe5cu, bind_mtx.ptr(), detail::fieldPtr(this, 0xe0));
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xa4));
            detail::writeField<u8>(this, 0x58, 1u);
        }
    }

    botw::abi::call<void>(0x02141a18u, this);
    void* actor = detail::ptrOf(mActor);
    f32 new_scale = detail::readField<f32>(actor, 0x274) + detail::readField<f32>(this, 0x50);
    const f32 max_scale = detail::readField<f32>(this, 0x54);
    if (new_scale > max_scale)
        new_scale = max_scale;
    detail::writeField<f32>(actor, 0x274, detail::readGlobal<f32>(0x10549e00u) * new_scale);
    detail::writeField<f32>(actor, 0x278, detail::readGlobal<f32>(0x10549e04u) * new_scale);
    detail::writeField<f32>(actor, 0x27c, detail::readGlobal<f32>(0x10549e08u) * new_scale);

    if (static_cast<f32>(*detail::ptrOf(mDeleteTime_s)) > zero) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x80));
        if (!(detail::readField<f32>(this, 0x80) > bbec)) {
            botw::GuestLocal<sead::SafeString> msg1(detail::globalPtr<const char>(0x1002bc04u));
            botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), msg1.ptr());
            botw::GuestLocal<sead::SafeString> msg2(detail::globalPtr<const char>(0x1002bc0cu));
            botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), msg2.ptr());

            if (void* chem_obj = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
                botw::abi::call<void>(0x031983c8u, chem_obj, 0u);
                if ((detail::readField<u32>(detail::readPtr(chem_obj, 0x14), 0x19c) & 1u) != 0u &&
                    (detail::readField<u8>(chem_obj, 0x86) & 1u) == 0u) {
                    botw::abi::call<void>(0x03197e04u, chem_obj, 1u);
                }
            }
            setFinished();
        }
    }
}

void ChemicalStayObject::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsBindToGeneratedActor_s), 0x0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_3 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_3 != nullptr) {
            if (res_2 == 0) {
                return;
            }
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_4 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_2 == 0) {
                return;
            }
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_5 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        }
    } else {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_6 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_7 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_7 != nullptr) {
            if (res_6 == 0) {
                return;
            }
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_8 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_6 == 0) {
                return;
            }
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_9 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        }
    }
}

BOTW_EXPORT(0x02140d7c, &ChemicalStayObject::construct);
BOTW_EXPORT(0x02140f90, &ChemicalStayObject::destroy);
BOTW_EXPORT(0x02141ce0, &ChemicalStayObject::calc_);
BOTW_EXPORT(0x0214237c, &ChemicalStayObject::leave_);
BOTW_EXPORT(0x02142760, &ChemicalStayObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02142438, &ChemicalStayObject::loadParams_);

} // namespace uking::action
