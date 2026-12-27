// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootingStarBrightTower.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ShootingStarBrightTower* ShootingStarBrightTower::construct(ShootingStarBrightTower* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = static_cast<ShootingStarBrightTower*>(detail::allocObject(0x80u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1009dd04u);
    for (s32 off = 0x18; off < 0x28; off += 4)
        detail::writeField<u32>(self, off, 0u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x28));

    const u32 zero_vec_x = detail::readGlobal<u32>(0x10549dd0u);
    const u32 zero_vec_y = detail::readGlobal<u32>(0x10549dd4u);
    const u32 zero_vec_z = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(self, 0x30, zero_vec_x);
    detail::writeField<u32>(self, 0x34, zero_vec_y);
    detail::writeField<u32>(self, 0x38, zero_vec_z);

    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, 0x3c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }

    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x1009dca0u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x1009dca4u));
    return self;
}

bool ShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5e8u, 0x1048a5e4u, 0x1009dc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009dc70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009dc60u>>(type);
}

bool ShootingStarBrightTower::init_(sead::Heap* heap) { return true; }

void ShootingStarBrightTower::loadParams_() {
    getStaticParam(&mDisappearDistance_s, "DisappearDistance");
    getDynamicParam(&mHitGroundAngle_d, "HitGroundAngle");
}

void ShootingStarBrightTower::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const f32 init_timer = detail::readGlobal<f32>(0x1009dca4u);
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x0348cfa4u, detail::readPtr(actor, 0xf4), init_timer);
    botw::abi::call<void>(0x03486d80u, detail::readPtr(detail::ptrOf(mActor), 0xf4),
                          detail::fieldPtr(this, 0x30), 1u);

    botw::GuestLocal<detail::LocalStorage<0x98>> raycast{};
    {
        botw::GuestLocal<be<u32>> base_layer(15u);
        botw::abi::call<void>(0x034cc1f8u, raycast.ptr(), 0u, base_layer.ptr());
    }
    for (const u32 bit : {8u, 2u, 10u, 9u, 16u}) {
        botw::GuestLocal<be<u32>> mask_bit(bit);
        botw::abi::call<void>(0x034c9b4cu, raycast.ptr(), mask_bit.ptr());
    }

    const f32 ray_step = detail::readGlobal<f32>(0x1009dca8u);
    const f32 ray_scale_step = detail::readField<f32>(this, 0x78) * ray_step;
    botw::GuestLocal<sead::Vector3f> start_pos{};
    start_pos->x =
        detail::readField<f32>(this, 0x30) - detail::readField<f32>(this, 0x6c) * ray_scale_step;
    start_pos->y =
        detail::readField<f32>(this, 0x34) - detail::readField<f32>(this, 0x70) * ray_scale_step;
    start_pos->z =
        detail::readField<f32>(this, 0x38) - detail::readField<f32>(this, 0x74) * ray_scale_step;
    botw::abi::call<void>(0x034c9e7cu, raycast.ptr(), start_pos.ptr(),
                          detail::fieldPtr(this, 0x6c));
    detail::writeField<u32>(raycast.ptr(), 0x54, 0u);

    const u32 hit = botw::abi::call<u32>(0x034cc2ccu, raycast.ptr());
    const f32 dt = detail::readGlobal<f32>(0x1009dcccu);
    if (hit != 0u) {
        botw::GuestLocal<sead::Vector3f> hit_pos{};
        botw::abi::call<void>(0x034c9f68u, raycast.ptr(), hit_pos.ptr());
        botw::GuestLocal<sead::Vector3f> hit_normal{};
        botw::abi::call<void>(0x034ca034u, raycast.ptr(), hit_normal.ptr());

        const f32 offset_len = detail::readGlobal<f32>(0x1009dcd0u);
        const f32 dir_off_x = detail::readField<f32>(this, 0x6c) * offset_len;
        const f32 dir_off_y = detail::readField<f32>(this, 0x70) * offset_len;
        const f32 dir_off_z = detail::readField<f32>(this, 0x74) * offset_len;
        const f32 nrm_off_x = static_cast<f32>(hit_normal->x) * offset_len;
        const f32 nrm_off_y = static_cast<f32>(hit_normal->y) * offset_len;
        const f32 nrm_off_z = static_cast<f32>(hit_normal->z) * offset_len;
        const f32 new_x = (static_cast<f32>(hit_pos->x) - dir_off_x) + nrm_off_x;
        const f32 new_y = (static_cast<f32>(hit_pos->y) - dir_off_y) + nrm_off_y;
        const f32 new_z = (static_cast<f32>(hit_pos->z) - dir_off_z) + nrm_off_z;
        hit_pos->x = new_x;
        hit_pos->y = new_y;
        hit_pos->z = new_z;

        const bool same_pos = (detail::readField<f32>(this, 0x48) == new_x) &&
                              (detail::readField<f32>(this, 0x58) == new_y) &&
                              (detail::readField<f32>(this, 0x68) == new_z);
        detail::writeField<f32>(this, 0x58, new_y);
        detail::writeField<f32>(this, 0x68, new_z);
        detail::writeField<f32>(this, 0x48, new_x);
        if (!same_pos) {
            botw::abi::call<void>(0x0383f49cu, detail::fieldPtr(this, 0x18),
                                  detail::fieldPtr(this, 0x3c));
        }
        botw::abi::call<void>(0x023b10b0u, hit_pos.ptr(), detail::globalPtr(0x1054a5a4u), 1u, dt);
        detail::writeField<f32>(this, 0x7c, init_timer);
    } else {
        detail::writeField<f32>(this, 0x78, detail::readField<f32>(this, 0x78) + ray_step);
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x7c), dt);
    }

    if (detail::readField<u32>(this, 0x28) != 0u || detail::readField<u8>(this, 0x2c) != 0u) {
        if (botw::abi::call<u32>(0x0378c788u, detail::fieldPtr(this, 0x28)) != 0u) {
            botw::abi::call<void>(0x0378c980u, detail::fieldPtr(this, 0x28));
            setFinished();
        }
        botw::abi::call<void>(0x034cc278u, raycast.ptr(), 2u);
        return;
    }

    void* cur_actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(cur_actor, 0x204);
    const f32 az = detail::readField<f32>(cur_actor, 0x224);
    const void* target_pos = botw::abi::call<const void*>(0x02b62a40u);
    const f32 dx = detail::readField<f32>(target_pos, 0x00) - ax;
    const f32 dz = detail::readField<f32>(target_pos, 0x08) - az;
    const f32 disappear_dist = static_cast<f32>(*detail::ptrOf(mDisappearDistance_s));
    const f32 limit_sq = disappear_dist * disappear_dist;
    const f32 dist_xz_sq = std::fmaf(dx, dx, dz * dz);

    auto get_slot2_obj = []() -> void* {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (!mgr || detail::readField<u32>(mgr, 0x45c) <= 2u)
            return nullptr;
        void* arr = detail::readPtr(mgr, 0x464);
        return detail::readPtr(arr, 0x08);
    };

    if (dist_xz_sq < limit_sq) {
        botw::GuestLocal<sead::Vector3f> mtx_pos{};
        detail::writeField<u32>(mtx_pos.ptr(), 0x00, detail::readField<u32>(this, 0x48));
        detail::writeField<u32>(mtx_pos.ptr(), 0x04, detail::readField<u32>(this, 0x58));
        detail::writeField<u32>(mtx_pos.ptr(), 0x08, detail::readField<u32>(this, 0x68));
        botw::abi::call<void>(0x023b10b4u, this, mtx_pos.ptr());
        if (void* obj = get_slot2_obj())
            botw::abi::call<void>(0x0364efd8u, obj);
    } else {
        void* obj = get_slot2_obj();
        const bool should_fail =
            (obj != nullptr && botw::abi::call<u32>(0x0364e954u, obj) != 0u) ||
            (detail::readField<f32>(this, 0x7c) > detail::readGlobal<f32>(0x1009dcd4u));
        if (should_fail) {
            if (void* obj2 = get_slot2_obj())
                botw::abi::call<void>(0x0364efd8u, obj2);
            setFailed();
        }
    }

    botw::abi::call<void>(0x034cc278u, raycast.ptr(), 2u);
}

BOTW_EXPORT(0x023b0d98, &ShootingStarBrightTower::construct);
BOTW_EXPORT(0x023b1c68, &ShootingStarBrightTower::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b0f18, &ShootingStarBrightTower::init_);
BOTW_EXPORT(0x023b1268, &ShootingStarBrightTower::calc_);
BOTW_EXPORT(0x023b17fc, &ShootingStarBrightTower::loadParams_);

} // namespace uking::action
