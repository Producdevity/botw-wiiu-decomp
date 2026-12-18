// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToPosition.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct NpcTagInfo {
    u8 pad0[0x44]{};
    gptr<const char> str{};
    be<s32> count{};
    u8 pad4c[4]{};
};
BOTW_CHECK_SIZE(NpcTagInfo, 0x50);

struct NpcFixedSafeString64 {
    gptr<char> str{};
    gptr<const void> vtable{};
    be<s32> capacity{};
    char buf[64]{};
};
BOTW_CHECK_SIZE(NpcFixedSafeString64, 0x4c);

[[maybe_unused]] f32 invSqrt(f32 x) {
    f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    f32 est_sq = static_cast<f32>(est * est);
    f32 half_est = static_cast<f32>(est * 0.5);
    f32 corr = static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(x), -3.0));
    return corr * half_est;
}

[[maybe_unused]] bool startsWithPrefix(const char* str, const char* prefix, u8 null_ch) {
    for (u32 i = 0;; ++i) {
        u8 pc = static_cast<u8>(prefix[i]);
        if (pc == null_ch)
            return true;
        if (static_cast<u8>(str[i]) != pc)
            return false;
    }
}

} // namespace

void NPCTurnToPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x1008827cu);
    }
    if (void* actor = detail::ptrOf(mActor); actor != nullptr)
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u));

    botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x28, 0u);
    detail::writeField<u8>(this, 0x29, 0u);
    detail::writeField<f32>(this, 0x2c, detail::readGlobal<f32>(0x10549dd0u));
    detail::writeField<f32>(this, 0x30, detail::readGlobal<f32>(0x10549dd4u));
    detail::writeField<f32>(this, 0x34, detail::readGlobal<f32>(0x10549dd8u));
    detail::writeField<u8>(this, 0x38, 0u);
    detail::writeField<f32>(this, 0x48, 8.0f);
    detail::writeField<f32>(this, 0x4c, 8.0f);
    detail::writeField<f32>(this, 0x50, -1.0f);

    if (botw::abi::call<u32>(0x03798bfcu, detail::ptrOf(mActor)) == 0u) {
        void* sub924 = detail::readPtr(detail::ptrOf(mActor), 0x39c);
        void* sub108 = detail::readPtr(sub924, 0x6c);
        botw::GuestLocal<NpcTagInfo> tag_info;
        botw::abi::call<void>(0x0377dd38u, sub108, tag_info.ptr());
        if (static_cast<s32>(tag_info->count) > 0) {
            u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
            const char* tag_str = detail::ptrOf(tag_info->str);
            const char* ss_pref = detail::globalPtr<const char>(0x100882a8u);
            const char* ww_pref = detail::globalPtr<const char>(0x100882acu);
            if (startsWithPrefix(tag_str, ss_pref, null_ch) ||
                startsWithPrefix(tag_str, ww_pref, null_ch)) {
                detail::writeField<u8>(this, 0x38, 1u);
            }
        }
    }

    if (botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)) == nullptr) {
        detail::writeField<u8>(this, 0x28, 1u);
        detail::setFinished(this);
        return;
    }

    botw::GuestLocal<NpcFixedSafeString64> action_name;
    action_name->str = action_name->buf;
    action_name->vtable = detail::globalPtr<const void>(0x10263950u);
    action_name->capacity = 64;
    botw::abi::call<void>(0x030b0fbcu, action_name.ptr());
    u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    *detail::ptrOf(action_name->str) = static_cast<char>(null_ch);
    action_name->vtable = detail::globalPtr<const void>(0x10088224u);

    void* sub912 = detail::readPtr(detail::ptrOf(mActor), 0x390);
    detail::vcallAt<void>(sub912, 0x0c, 0xfc, action_name.ptr());

    void* actor = detail::ptrOf(mActor);
    f32 fx = detail::readField<f32>(actor, 0x200);
    f32 fy = 0.0f;
    f32 fz = detail::readField<f32>(actor, 0x220);
    f32 fsq = std::fmaf(fx, fx, fz * fz);
    if (fsq > 0.0f) {
        f32 inv = invSqrt(fsq);
        fx *= inv;
        fy *= inv;
        fz *= inv;
        actor = detail::ptrOf(mActor);
    }

    f32 pos_x = static_cast<f32>(*detail::ptrOf(mPosX_d));
    volatile f32 pos_y = static_cast<f32>(*detail::ptrOf(mPosY_d));
    (void)pos_y;
    f32 pos_z = static_cast<f32>(*detail::ptrOf(mPosZ_d));
    f32 tx = pos_x - detail::readField<f32>(actor, 0x204);
    f32 ty = 0.0f;
    f32 tz = pos_z - detail::readField<f32>(actor, 0x224);
    detail::writeField<f32>(this, 0x1c, tx);
    detail::writeField<f32>(this, 0x20, ty);
    detail::writeField<f32>(this, 0x24, tz);
    f32 tsq = std::fmaf(tx, tx, tz * tz);
    if (tsq > 0.0f) {
        f32 inv = invSqrt(tsq);
        tx *= inv;
        ty *= inv;
        tz *= inv;
        detail::writeField<f32>(this, 0x1c, tx);
        detail::writeField<f32>(this, 0x20, ty);
        detail::writeField<f32>(this, 0x24, tz);
    }

    f32 inv_t = 1.0f / detail::readField<f32>(this, 0x48);
    f32 dx = (tx - fx) * inv_t;
    f32 dy = (ty - fy) * inv_t;
    f32 dz = (tz - fz) * inv_t;

    detail::writeField<f32>(this, 0x3c, fx);
    detail::writeField<f32>(this, 0x40, fy);
    detail::writeField<f32>(this, 0x44, fz);
    detail::writeField<f32>(this, 0x54, dx);
    detail::writeField<f32>(this, 0x58, dy);
    detail::writeField<f32>(this, 0x5c, dz);
    detail::writeField<f32>(this, 0x60, dx);
    detail::writeField<f32>(this, 0x64, dy);
    detail::writeField<f32>(this, 0x68, dz);

    botw::GuestLocal<sead::Vector3f> fwd_vec;
    fwd_vec->x = fx;
    fwd_vec->y = fy;
    fwd_vec->z = fz;
    botw::GuestLocal<sead::Vector3f> cross_out;
    botw::GuestLocal<be<f32>> angle_out;
    botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), fwd_vec.ptr(),
                          detail::fieldPtr(this, 0x1c), detail::globalPtr(0x10549de8u));

    if (void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394); as_ctrl != nullptr) {
        f32 deg = (static_cast<f32>(*angle_out) * detail::readGlobal<f32>(0x100882a4u)) *
                  static_cast<f32>(cross_out->y);
        botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, deg);
    }

    if (detail::readField<u8>(this, 0x28) != 0u) {
        detail::setFinished(this);
        return;
    }

    bool has_talk_turn = false;
    if (void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394); as_ctrl != nullptr) {
        botw::GuestLocal<sead::SafeString> talk_turn(sead::SafeString::fromGuestAddr(0x100882b0u));
        if (botw::abi::call<u32>(0x0370d704u, as_ctrl, talk_turn.ptr()) != 0u)
            has_talk_turn = true;
    }
    if (has_talk_turn)
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100882b0u), 0u, 0u, 0u, -1.0f);
    else
        detail::writeField<u8>(this, 0x38, 1u);
}

void NPCTurnToPosition::loadParams_() {
    getDynamicParam(&mPosX_d, "PosX");
    getDynamicParam(&mPosY_d, "PosY");
    getDynamicParam(&mPosZ_d, "PosZ");
}

bool NPCTurnToPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ec8u, 0x10489ec4u, 0x100881e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100881d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100881c4u>>(type);
}

BOTW_EXPORT(0x02339778, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023397d4, &NPCTurnToPosition::enter_);
BOTW_EXPORT(0x0233a1f0, &NPCTurnToPosition::loadParams_);
BOTW_EXPORT(0x0233aa00, &NPCTurnToPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
