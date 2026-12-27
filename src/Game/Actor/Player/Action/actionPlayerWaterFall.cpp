// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterFall.h"

#include <array>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WaterFallContactIter {
    gptr<gptr<u8>> cur{};
    BOTW_PAD(0x04, 0x04);
    gptr<gptr<u8>> end{};
    BOTW_PAD(0x0c, 0x08);
};
BOTW_CHECK_SIZE(WaterFallContactIter, 0x14);

f32 invSqrtStep(f32 x, u32 three_addr, u32 half_addr) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * detail::readGlobal<f32>(half_addr);
    return -std::fmaf(est_sq, x, -detail::readGlobal<f32>(three_addr)) * half_est;
}

void initGuestSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

[[maybe_unused]] void ai_PlayerWaterFall_enter_(ksys::act::ai::Ai* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(self->mActor);
    detail::writeField<u32>(actor, 0x844, detail::readField<u32>(actor, 0x844) & ~0x01000000u);
    botw::abi::call<void>(0x02d97c40u, actor, 0u, 0u);
    actor = detail::ptrOf(self->mActor);
    if (((detail::readField<u16>(actor, 0x1e7c) >> 2) & 1u) != 0u) {
        detail::vcallAt<void>(detail::fieldPtr(actor, 0x1e7c), 0xc, 0x6c, 2u);
    }

    botw::GuestLocal<std::array<u8, 0x10>> actor_ref{};
    botw::abi::call<void>(0x03172cc0u, detail::readGlobalPtr(0x1046ce48u), actor_ref.ptr());
    if (detail::readField<u32>(actor_ref.ptr(), 0x4) == 0u) {
        detail::setFailed(self);
        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        return;
    }

    void* sub = botw::abi::call<void*>(0x030e1b88u, actor_ref.ptr());
    void* holder = (sub != nullptr) ? botw::abi::call<void*>(0x0313834cu, sub) : nullptr;
    if (holder != nullptr) {
        void* rail = detail::readPtr(holder, 0x0);
        detail::writePtr(self, 0x64, rail);
        if (rail == nullptr) {
            detail::setFailed(self);
            botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            return;
        }
    }

    void* rail = detail::readPtr(self, 0x64);
    const u32 count = botw::abi::call<u32>(0x0314dae8u, rail);
    const f32 param = static_cast<f32>(static_cast<s32>(count - 1u));
    botw::GuestLocal<sead::Vector3f> rail_pt{};
    botw::abi::call<void>(0x0314e300u, rail_pt.ptr(), detail::readPtr(self, 0x64), param);

    actor = detail::ptrOf(self->mActor);
    detail::writeField<f32>(actor, 0xa14,
                            (static_cast<f32>(rail_pt->y) - detail::readField<f32>(actor, 0x123c)) +
                                detail::readGlobal<f32>(0x101e2488u));

    void* actor_sub = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
    detail::writeField<u32>(self, 0x58, detail::readField<u32>(actor_sub, 0x0c));
    detail::writeField<u32>(self, 0x5c, detail::readField<u32>(actor_sub, 0x1c));
    detail::writeField<u32>(self, 0x60, detail::readField<u32>(actor_sub, 0x2c));

    detail::writeField<u32>(self, 0x4c, detail::readField<u32>(actor_sub, 0x08));
    detail::writeField<u32>(self, 0x50, detail::readField<u32>(actor_sub, 0x18));
    detail::writeField<u32>(self, 0x54, detail::readField<u32>(actor_sub, 0x28));

    const f32 x = detail::readField<f32>(actor_sub, 0x08);
    const f32 y = detail::readField<f32>(actor_sub, 0x18);
    const f32 z = detail::readField<f32>(actor_sub, 0x28);
    const f32 len_sq = std::fma(z, z, std::fma(x, x, y * y));
    const f32 zero_thresh = detail::readGlobal<f32>(0x101e2450u);
    if (len_sq > zero_thresh) {
        const f32 inv = invSqrtStep(len_sq, 0x101e2490u, 0x101e248cu);
        detail::writeField<f32>(self, 0x4c, x * inv);
        detail::writeField<f32>(self, 0x50, y * inv);
        detail::writeField<f32>(self, 0x54, z * inv);
    }

    botw::GuestLocal<std::array<u8, 0x684>> inline_pack{};
    botw::abi::call<void>(0x0420cbd8u, inline_pack.ptr(), 0x20u, 0x34u, 0x02d307a0u);
    detail::writeField<u32>(inline_pack.ptr(), 0x680, 0u);
    botw::GuestLocal<sead::SafeString> key;
    initGuestSafeString(*key, 0x101e2494u);
    botw::abi::call<void>(0x030ec7dcu, inline_pack.ptr(), detail::fieldPtr(self, 0x58), key.ptr(),
                          0xffffffffu);

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(self->mActor));
    if (phys != nullptr) {
        detail::writeField<u32>(self, 0x68, detail::readField<u32>(phys, 0x120));
        detail::writeField<f32>(phys, 0x120, zero_thresh);
        detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) & ~0x8u);
    }

    if (botw::abi::call<u32>(0x037b84ecu, self) == 0u) {
        u32 action_name = 0x101e24b8u;
        if (detail::vcallAt<u32>(detail::ptrOf(self->mActor), 0xe8, 0x60c) != 0u) {
            action_name = 0x101e24a0u;
        }
        botw::abi::call<void>(0x02d2fce0u, self, detail::globalPtr(action_name), inline_pack.ptr());
    }

    botw::abi::call<void>(0x0420cd64u, inline_pack.ptr(), 0x20u, 0x34u, 0x02d3083cu, 0u, 0u);
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

} // namespace

void PlayerWaterFall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x400u);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x10u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x4000u);

    const auto* front_dir = detail::ptrOf(mFrontDir_d);
    botw::GuestLocal<sead::Vector3f> neg_dir{};
    neg_dir->x = -static_cast<f32>(front_dir->x);
    neg_dir->y = -static_cast<f32>(front_dir->y);
    neg_dir->z = -static_cast<f32>(front_dir->z);
    botw::abi::call<void>(0x02d68e38u, actor, neg_dir.ptr(), detail::readGlobal<f32>(0x101dd684u));
    botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(0x101dd694u), 1u,
                          detail::readGlobal<f32>(0x101dd688u));

    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys != nullptr) {
        botw::GuestLocal<be<u32>> mode(3u);
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
        detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) | 0x20000u);
    }

    void* rail = detail::ptrOf(*detail::ptrOf(mRailPtr_d));
    if (rail == nullptr) {
        detail::setFailed(this);
        return;
    }

    void* path_ctrl = detail::fieldPtr(this, 0x20);
    botw::abi::call<void>(0x033a613cu, path_ctrl, rail, detail::readGlobal<f32>(0x101dd68cu));
    const f32 step_scale = detail::readGlobal<f32>(0x101dd690u);
    detail::vcallAt<void>(path_ctrl, 0x44, 0x24, 0u, 0u,
                          step_scale * detail::readField<f32>(actor, 0x1b18));

    void* pt_40 = detail::fieldPtr(this, 0x40);
    while (true) {
        void* cur_pos = botw::abi::call<void*>(0x033a6198u, pt_40);
        if (!(detail::readField<f32>(cur_pos, 0x4) <
              detail::readField<f32>(detail::ptrOf(mActor), 0x123c))) {
            break;
        }
        detail::vcallAt<void>(path_ctrl, 0x44, 0x24, 0u, 0u,
                              step_scale * detail::readField<f32>(detail::ptrOf(mActor), 0x1b18));
    }
}

void PlayerWaterFall::calc_() {
    void* path_ctrl = detail::fieldPtr(this, 0x20);
    if (botw::abi::call<u32>(0x033a5e98u, path_ctrl) == 0u) {
        detail::setFailed(this);
        return;
    }

    void* pt_40 = detail::fieldPtr(this, 0x40);
    void* target_pos = botw::abi::call<void*>(0x033a6198u, pt_40);
    void* actor = detail::ptrOf(mActor);
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, target_pos, detail::fieldPtr(actor, 0x1238));
    const f32 thresh = detail::readField<f32>(actor, 0x1b18);
    const f32 step_scale = detail::readGlobal<f32>(0x101dd690u);
    if (dist < thresh) {
        detail::vcallAt<void>(path_ctrl, 0x44, 0x24, 0u, 0u, step_scale * thresh);
    }

    target_pos = botw::abi::call<void*>(0x033a6198u, pt_40);
    actor = detail::ptrOf(mActor);
    f32 dx = detail::readField<f32>(target_pos, 0x0) - detail::readField<f32>(actor, 0x1238);
    f32 dy = detail::readField<f32>(target_pos, 0x4) - detail::readField<f32>(actor, 0x123c);
    f32 dz = detail::readField<f32>(target_pos, 0x8) - detail::readField<f32>(actor, 0x1240);
    const f32 len_sq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));
    if (len_sq > detail::readGlobal<f32>(0x101dd68cu)) {
        const f32 inv = invSqrtStep(len_sq, 0x101dd6a4u, 0x101dd690u);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    const f32 speed =
        static_cast<f32>(*detail::ptrOf(mSpeedClimb_s)) * detail::readGlobal<f32>(0x101dd6a8u);
    botw::GuestLocal<sead::Vector3f> vel{};
    vel->x = dx * speed;
    vel->y = dy * speed;
    vel->z = dz * speed;

    if (botw::abi::call<u32>(0x033a633cu, path_ctrl) != 0u) {
        detail::setFinished(this);
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, phys, vel.ptr());
    botw::abi::call<void>(0x0344b1dcu, phys, detail::fieldPtr(detail::ptrOf(mActor), 0x1568));

    void* col = botw::abi::call<void*>(0x0344e750u, phys);
    if (col == nullptr) {
        return;
    }
    void* list = detail::readPtr(col, 0x8);
    if (list == nullptr) {
        return;
    }

    botw::GuestLocal<WaterFallContactIter> check{};
    botw::abi::call<void>(0x034cefacu, check.ptr(), detail::fieldPtr(col, 0x34), list);
    if (detail::ptrOf(check->cur) == detail::ptrOf(check->end)) {
        return;
    }

    botw::GuestLocal<WaterFallContactIter> it{};
    botw::GuestLocal<WaterFallContactIter> end{};
    botw::abi::call<void>(0x034cefacu, it.ptr(), detail::fieldPtr(col, 0x34), list);
    botw::abi::call<void>(0x034cf0b4u, end.ptr(), detail::fieldPtr(col, 0x34), list, 1u);
    while (detail::ptrOf(it->cur) != detail::ptrOf(end->cur)) {
        void* entry = detail::ptrOf(*detail::ptrOf(it->cur));
        void* body = detail::readPtr(entry, 0x4);
        if (body != nullptr) {
            const u32 layer = botw::abi::call<u32>(0x03487148u, body);
            if (layer == 0u || layer == 2u || layer == 12u) {
                detail::setFailed(this);
            }
        }
        auto* cur = detail::ptrOf(it->cur);
        auto* finish = detail::ptrOf(it->end);
        do {
            ++cur;
        } while (cur != finish && (detail::readField<u8>(detail::ptrOf(*cur), 0x44) & 1u) != 0u);
#if BOTW_GUEST_LAYOUT
        it->cur = gptr<gptr<u8>>::from_raw(botw::host_to_guest(cur));
#else
        it->cur = cur;
#endif
    }
}

void PlayerWaterFall::loadParams_() {
    getStaticParam(&mSpeedClimb_s, "SpeedClimb");
    getDynamicParam(&mRailPtr_d, "RailPtr");
    getDynamicParam(&mFrontDir_d, "FrontDir");
}

bool PlayerWaterFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900ccu, 0x10491170u, 0x101dd674u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd664u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd634u>>(type);
}

bool PlayerWaterFall::isChangeable() const { return false; }

BOTW_EXPORT(0x02cf8f80, &PlayerWaterFall::calc_);
BOTW_EXPORT(0x02cf9314, &PlayerWaterFall::loadParams_);

BOTW_EXPORT(0x02cf9c28, &PlayerWaterFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf9d68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf9dbc, &PlayerWaterFall::isChangeable);

BOTW_EXPORT(0x02d2fce4, &ai_PlayerWaterFall_enter_);

} // namespace uking::action
