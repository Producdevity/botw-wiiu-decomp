// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRemainsBlow.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

namespace {

u32 lookupRemainsBlowAtan(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 computeRemainsBlowYaw(f32 dx, f32 dz, f32 zero_f) {
    if (dz == zero_f && dx == zero_f)
        return 0u;
    if (!(dz < zero_f)) {
        if (!(dx < zero_f)) {
            if (!(dz < dx))
                return lookupRemainsBlowAtan(dx / dz);
            return 0x40000000u - lookupRemainsBlowAtan(dz / dx);
        }
        if (!(dz < -dx))
            return static_cast<u32>(-static_cast<s32>(lookupRemainsBlowAtan(-(dx / dz))));
        return 0xc0000000u + lookupRemainsBlowAtan(-(dz / dx));
    }
    if (!(dx < zero_f)) {
        if (!(-dz < dx))
            return 0x80000000u - lookupRemainsBlowAtan(-(dx / dz));
        return 0x40000000u + lookupRemainsBlowAtan(-(dz / dx));
    }
    if (!(dz > dx))
        return 0x80000000u + lookupRemainsBlowAtan(dx / dz);
    return 0xc0000000u - lookupRemainsBlowAtan(dz / dx);
}

} // namespace

bool PlayerRemainsBlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffe0u, 0x10491080u, 0x101d6358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6318u>>(type);
}

void PlayerRemainsBlow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerRemainsBlow::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    void* blow_obj = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    f32 scale = detail::readGlobal<f32>(0x101d6368u);
    if (blow_obj != nullptr) {
        botw::GuestLocal<sead::Vector3f> blow_vec{};
        if (detail::vcallAt<u32>(blow_obj, 0x1c, 0x104, blow_vec.ptr()) != 0u) {
            scale = botw::abi::call<f32>(0x03c6fcf0u, blow_vec.ptr());
        }
    }

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x80000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x02000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x2000u);

    const f32 speed_a = static_cast<f32>(*detail::ptrOf(mInitSpeed_s)) * scale;
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, speed_a);
    const f32 speed_b = static_cast<f32>(*detail::ptrOf(mInitSpeed_s)) * scale;
    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x1ae4, speed_b);
    detail::writeField<f32>(actor, 0x1ae8, speed_b);

    if (void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a3e8u, model, 1u);
        const f32 jump_height = static_cast<f32>(*detail::ptrOf(mJumpHeight_s)) * scale;
        botw::abi::call<void>(0x0344e840u, model, jump_height);
    }

    const f32 zero_f = detail::readGlobal<f32>(0x101d636cu);
    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = zero_f;
    dir->y = zero_f;
    dir->z = zero_f;
    if (blow_obj != nullptr) {
        detail::vcallAt<void>(blow_obj, 0x1c, 0xf4, dir.ptr());
    }
    const f32 dz = static_cast<f32>(dir->z);
    const f32 dx = static_cast<f32>(dir->x);
    const u32 yaw = computeRemainsBlowYaw(dx, dz, zero_f);

    botw::GuestLocal<be<u32>> cur_yaw{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    const u32 masked_diff = (yaw - static_cast<u32>(*cur_yaw)) & mask;

    botw::GuestLocal<be<u32>> angle_arg(masked_diff);
    botw::GuestLocal<be<u32>> flag_arg(mask & 0x20000000u);
    const u8 turn_res =
        botw::abi::call<u8>(0x02d69d4cu, detail::ptrOf(mActor), angle_arg.ptr(), flag_arg.ptr());
    detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, turn_res);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, yaw);

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::GuestLocal<be<u32>> diff_arg((yaw - static_cast<u32>(*cur_yaw)) & mask);
    const s32 abs_diff = botw::abi::call<s32>(0x037cd5acu, diff_arg.ptr());
    const f32 angle_deg = static_cast<f32>(abs_diff) * detail::readGlobal<f32>(0x1058039cu);
    botw::abi::call<void>(0x03713060u, as_list, 9u, 0u, angle_deg);

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                          botw::global_ptr_at<const char, 0x101d637cu>(), 1u,
                          detail::readGlobal<f32>(0x101d6378u));
    botw::GuestLocal<be<u32>> one(1u);
    botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), one.ptr(), 1u);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8ec, detail::readField<u32>(actor, 0x8ec) & 0xfffffffeu);
}

void PlayerRemainsBlow::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    }
    detail::setFinished(this);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cc1724, &PlayerRemainsBlow::enter_);
BOTW_EXPORT(0x02cc1b84, &PlayerRemainsBlow::calc_);
BOTW_EXPORT(0x02cc1bcc, &PlayerRemainsBlow::loadParams_);
BOTW_EXPORT(0x02cc1f04, &PlayerRemainsBlow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc2044, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cc16b4, &constructActionWithPad<PlayerRemainsBlow, 0x101d63a8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
