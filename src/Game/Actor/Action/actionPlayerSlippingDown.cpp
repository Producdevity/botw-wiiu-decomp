// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerSlippingDown.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct SlipDownMatrix33f {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(SlipDownMatrix33f, 0x24);

bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* a = lhs.cstr();
    rhs.callAssureTermination();
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

bool isCurrentAS(void* as_list, u32 str_addr) {
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(str_addr));
    return safeStringEqual(*cur_as, *target);
}

void playSlipAS(void* as_list, u32 str_addr, f32 blend) {
    botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(str_addr));
    botw::abi::call<void>(0x0370dcf8u, as_list, str.ptr(), 0u, 0u, 1u, blend, blend);
    botw::abi::call<void>(0x0370dcf8u, as_list, str.ptr(), 1u, 0u, 1u, blend, blend);
}

} // namespace

bool PlayerSlippingDown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490028u, 0x10493260u, 0x102b46acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b469cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b468cu>>(type);
}

bool PlayerSlippingDown::init_(sead::Heap* heap) { return true; }

void PlayerSlippingDown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    if (!isCurrentAS(as_list, 0x102b46c8u)) {
        playSlipAS(as_list, 0x102b46d0u, detail::readGlobal<f32>(0x102b46c0u));
    }

    const u32 blend_bits = detail::readGlobal<u32>(0x102b46c0u);
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x40c);
    botw::GuestLocal<detail::LocalStorage<0x20>> vel_buf{};
    const u32 got_vel = detail::vcallAt<u32>(ctrl, 0x00, 0x16c, vel_buf.ptr());
    const u32 zero_bits = detail::readGlobal<u32>(0x102b46bcu);
    const f32 zero_f = detail::bitsToFloat(zero_bits);

    if (got_vel == 0u) {
        if (detail::readBool(*detail::ptrOf(mIsAddImpulse_d))) {
            const f32 lin = static_cast<f32>(*detail::ptrOf(mInitAddLinearImpulse_d));
            const f32 px = detail::readField<f32>(phys, 0x34);
            const f32 py = detail::readField<f32>(phys, 0x38);
            const f32 pz = detail::readField<f32>(phys, 0x3c);

            botw::GuestLocal<sead::Vector3f> lin_vec{};
            lin_vec->x = px * lin;
            lin_vec->y = py * lin;
            lin_vec->z = pz * lin;

            const f32 roll = static_cast<f32>(*detail::ptrOf(mInitAddRollImpulse_d));
            const f32 rx = px * roll;
            const f32 ry = py * roll;
            const f32 rz = pz * roll;

            botw::GuestLocal<sead::Vector3f> euler{};
            euler->x = zero_f;
            euler->y = detail::readGlobal<f32>(0x102b46c4u);
            euler->z = zero_f;

            botw::GuestLocal<SlipDownMatrix33f> mtx{};
            botw::abi::call<void>(0x020344ecu, mtx.ptr(), euler.ptr());

            botw::GuestLocal<sead::Vector3f> roll_vec{};
            roll_vec->x = std::fmaf(
                static_cast<f32>(mtx->m[0][2]), rz,
                std::fmaf(static_cast<f32>(mtx->m[0][0]), rx, static_cast<f32>(mtx->m[0][1]) * ry));
            roll_vec->y = std::fmaf(
                static_cast<f32>(mtx->m[1][2]), rz,
                std::fmaf(static_cast<f32>(mtx->m[1][0]), rx, static_cast<f32>(mtx->m[1][1]) * ry));
            roll_vec->z = std::fmaf(
                static_cast<f32>(mtx->m[2][2]), rz,
                std::fmaf(static_cast<f32>(mtx->m[2][0]), rx, static_cast<f32>(mtx->m[2][1]) * ry));

            void* sub_15c = detail::vcallAt<void*>(ctrl, 0x00, 0x15c);
            void* sub_74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
            botw::abi::call<void>(0x0335d224u, sub_74, lin_vec.ptr(), roll_vec.ptr(), sub_15c);
        } else {
            void* sub_15c = detail::vcallAt<void*>(ctrl, 0x00, 0x15c);
            void* sub_74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
            botw::abi::call<void>(0x0335d224u, sub_74, detail::globalPtr(0x10549dd0u),
                                  detail::globalPtr(0x10549dd0u), sub_15c);
        }
    } else {
        botw::abi::call<void>(0x0344ae90u, phys, vel_buf.ptr());
        const f32 len = botw::abi::call<f32>(0x03c6fcf0u, vel_buf.ptr());
        f32 clamped = len * detail::readGlobal<f32>(0x1046d8acu);
        const f32 min_spd = detail::readGlobal<f32>(0x1046d8b0u);
        if (clamped < min_spd) {
            clamped = min_spd;
        } else {
            const f32 max_spd = detail::readGlobal<f32>(0x1046d8b4u);
            if (clamped > max_spd)
                clamped = max_spd;
        }

        botw::GuestLocal<sead::Vector3f> impulse{};
        impulse->x = zero_f;
        impulse->y = clamped;
        impulse->z = zero_f;
        void* sub_74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        botw::abi::call<void>(0x0335d224u, sub_74, impulse.ptr(), detail::globalPtr(0x10549dd0u),
                              1u);
    }

    const u32 dmg_interval_bits = detail::readField<u32>(detail::ptrOf(mDamageInterval_s), 0x0);
    detail::writeField<u32>(this, 0x30, dmg_interval_bits);
    detail::writeField<u32>(this, 0x34, dmg_interval_bits);
    detail::writeField<u32>(this, 0x38, blend_bits);
    detail::writeField<u32>(this, 0x3c, zero_bits);
    detail::writeField<u32>(this, 0x40, zero_bits);

    botw::GuestLocal<be<u32>> mode(2u);
    botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
    detail::writeField<u8>(this, 0x44, 0u);
    void* param = detail::vcallAt<void*>(ctrl, 0x00, 0x294);
    botw::abi::call<void>(0x0344a830u, phys, param);
}

void PlayerSlippingDown::calc_() {
    const f32 blend = detail::readGlobal<f32>(0x102b46c0u);
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* sub_3a0 = detail::readPtr(actor, 0x3a0);

    if (detail::readField<u8>(this, 0x44) == 0u) {
        if (botw::abi::call<u32>(0x034c1614u, sub_3a0) != 0u) {
            playSlipAS(as_list, 0x102b4708u, blend);
            detail::writeField<u8>(this, 0x44, 1u);
        } else if (isCurrentAS(as_list, 0x102b4700u) &&
                   botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u) {
            playSlipAS(as_list, 0x102b471cu, blend);
        }
    } else if (isCurrentAS(as_list, 0x102b4708u) &&
               botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u) {
        playSlipAS(as_list, 0x102b471cu, blend);
    }

    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x40c);
    void* sub_74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    if (((detail::readField<u32>(sub_74, 0xb0) >> 7) & 1u) != 0u)
        detail::setFinished(this);

    void* sub_74_rate = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    botw::abi::call<void>(0x03713060u, as_list, 0xbu, 0u,
                          detail::readField<f32>(sub_74_rate, 0xd0));
    void* sub_74_obj = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    void* sub10 = detail::readPtr(sub_74_obj, 0x10);
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));

    botw::GuestLocal<sead::Vector3f> vel_out{};
    if (detail::readField<f32>(this, 0x30) > detail::readGlobal<f32>(0x102b46e0u)) {
        if (botw::abi::call<u32>(0x034c1614u, sub_3a0) == 0u) {
            botw::GuestLocal<sead::Vector3f> pos_a{};
            botw::GuestLocal<sead::Vector3f> pos_b{};
            botw::abi::call<void>(0x0344f17cu, phys, pos_a.ptr());
            botw::abi::call<void>(0x03488aecu, sub10, pos_b.ptr());
            pos_b->x = static_cast<f32>(pos_b->x) - static_cast<f32>(pos_a->x);
            pos_b->y = static_cast<f32>(pos_b->y) - static_cast<f32>(pos_a->y);
            pos_b->z = static_cast<f32>(pos_b->z) - static_cast<f32>(pos_a->z);
            const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, pos_b.ptr());
            const f32 scaled = (speed * detail::readGlobal<f32>(0x102b46e4u)) /
                               detail::readGlobal<f32>(0x102b46e8u);
            if (!(scaled < static_cast<f32>(*detail::ptrOf(mEnableSpeedDamage_s))))
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x30));
        }
        botw::abi::call<void>(0x03488aecu, sub10, vel_out.ptr());
    } else {
        detail::vcallAt<void>(ctrl, 0x00, 0x194, static_cast<u32>(*detail::ptrOf(mDamageVal_s)));
        const u32 dmg_interval_bits = detail::readField<u32>(detail::ptrOf(mDamageInterval_s), 0x0);
        detail::writeField<f32>(this, 0x38, blend);
        detail::writeField<u32>(this, 0x34, dmg_interval_bits);
        detail::writeField<u32>(this, 0x30, dmg_interval_bits);
        botw::abi::call<void>(0x03488aecu, sub10, vel_out.ptr());
    }

    f32 vx = -static_cast<f32>(vel_out->x);
    f32 vy = detail::readGlobal<f32>(0x102b46ecu);
    f32 vz = -static_cast<f32>(vel_out->z);
    vel_out->x = vx;
    vel_out->y = vy;
    vel_out->z = vz;

    const u32 zero_bits = detail::readGlobal<u32>(0x102b46bcu);
    const f32 zero_f = detail::bitsToFloat(zero_bits);
    f32 sq = std::fmaf(vx, vx, vz * vz);
    if (sq > zero_f) {
        const f32 inv = detail::invSqrt(sq);
        vx *= inv;
        vy *= inv;
        vz *= inv;
        vel_out->x = vx;
        vel_out->y = vy;
        vel_out->z = vz;
        sq *= inv;
    }

    if (sq > detail::readGlobal<f32>(0x1046d8a8u)) {
        botw::abi::call<void>(0x0344a29cu, phys, vel_out.ptr());
        botw::abi::call<void>(0x0344b2bcu, phys, vel_out.ptr());
        botw::GuestLocal<sead::Vector3f> pos_72{};
        botw::abi::call<void>(0x0348957cu, sub10, pos_72.ptr());
        pos_72->y = static_cast<f32>(pos_72->y) - detail::readGlobal<f32>(0x102b46f8u);
        botw::abi::call<void>(0x0344b168u, phys, pos_72.ptr());
    }

    const f32 step = detail::readGlobal<f32>(0x102b46fcu);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x3c), step);
    if (botw::abi::call<u32>(0x034c1614u, sub_3a0) == 0u) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x40), step);
    } else {
        detail::writeField<u32>(this, 0x40, zero_bits);
    }
}

void PlayerSlippingDown::leave_() {
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x40c);
    if (detail::vcallAt<u32>(ctrl, 0x00, 0x1c4) != 0 &&
        detail::vcallAt<u32>(ctrl, 0x00, 0x1cc) == 0) {
        void* sub = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        botw::abi::call<void>(0x0335d250u, sub);
        void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        u32 flag = botw::abi::call<u32>(0x0344a538u, obj, 0u) ^ 1u;
        botw::GuestLocal<be<u32>> flag_buf(flag);
        botw::abi::call<void>(0x0344a898u, obj, flag_buf.ptr());
        botw::abi::call<void>(0x0344ae90u, obj, detail::globalPtr(0x10549dd0u));
    }
    if (void* obj2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        void* param = detail::vcallAt<void*>(ctrl, 0x00, 0x28c);
        botw::abi::call<void>(0x0344a830u, obj2, param);
    }
}

void PlayerSlippingDown::loadParams_() {
    getStaticParam(&mDamageInterval_s, "DamageInterval");
    getStaticParam(&mDamageVal_s, "DamageVal");
    getStaticParam(&mChangeableInterval_s, "ChangeableInterval");
    getStaticParam(&mChangeableIntervalInAir_s, "ChangeableIntervalInAir");
    getStaticParam(&mEnableSpeedDamage_s, "EnableSpeedDamage");
    getDynamicParam(&mInitAddLinearImpulse_d, "InitAddLinearImpulse");
    getDynamicParam(&mInitAddRollImpulse_d, "InitAddRollImpulse");
    getDynamicParam(&mIsAddImpulse_d, "IsAddImpulse");
}

bool PlayerSlippingDown::isChangeable() const {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    u32 res_2 = botw::abi::call<u32>(0x034c1614u, val_1);
    if (res_2 == 0) {
        f32 fval_3 = detail::readField<f32>(this, 0x40);
        f32 fval_4 = detail::readField<f32>(detail::ptrOf(mChangeableIntervalInAir_s), 0x0);
        if (!(fval_3 < fval_4)) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    } else {
        f32 fval_5 = detail::readField<f32>(this, 0x3c);
        f32 fval_6 = detail::readField<f32>(detail::ptrOf(mChangeableInterval_s), 0x0);
        if (fval_5 < fval_6) {
            return ((0u & 0xffu)) != 0;
        } else {
            return ((1u & 0xffu)) != 0;
        }
    }
}

BOTW_EXPORT(0x03348c48, &PlayerSlippingDown::isChangeable);
BOTW_EXPORT(0x0334a328, &PlayerSlippingDown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03348bf4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03348cbc, &PlayerSlippingDown::init_);
BOTW_EXPORT(0x03348cc4, &PlayerSlippingDown::enter_);
BOTW_EXPORT(0x033492dc, &PlayerSlippingDown::calc_);
BOTW_EXPORT(0x03349988, &PlayerSlippingDown::leave_);
BOTW_EXPORT(0x03349a90, &PlayerSlippingDown::loadParams_);

} // namespace uking::action
