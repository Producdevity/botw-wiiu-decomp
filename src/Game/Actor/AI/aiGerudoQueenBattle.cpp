// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoQueenBattle.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100fff70u>;
using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x100fffa0u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct GerudoSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tail_str{};
};
BOTW_CHECK_SIZE(GerudoSpawnPack, 0xcc);

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

f32 invSqrtWithConstants(f32 x, f32 half_const, f32 three_const) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * static_cast<f64>(half_const));
    return std::fmaf(-estimate_squared, x, three_const) * half_estimate;
}

} // namespace

GerudoQueenBattle* GerudoQueenBattle::construct(GerudoQueenBattle* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GerudoQueenBattle*>(detail::allocObject(0xe8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101001e0u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x44));

    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u8>(self, 0x54, 0u);
    detail::writeField<u8>(self, 0x55, 0u);
    copyMatrix34fIdent(self, 0x58);
    copyMatrix34fIdent(self, 0x88);

    const u32 vec_xy = detail::readGlobal<u32>(0x1010001cu);
    const u32 vec_z = detail::readGlobal<u32>(0x10100030u);
    detail::writeField<u32>(self, 0xb8, vec_xy);
    detail::writeField<u32>(self, 0xbc, vec_xy);
    detail::writeField<u32>(self, 0xc0, vec_z);
    detail::writeField<u8>(self, 0xc4, 0u);
    detail::writeField<u32>(self, 0xc8, 0u);

    const u32 u_val = detail::readGlobal<u32>(0x10100020u);
    fillVec3(self, 0xcc, u_val);
    fillVec3(self, 0xd8, u_val);
    detail::writeField<u32>(self, 0xe4, 0u);
    return self;
}

bool GerudoQueenBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048903cu, 0x1048c1c0u, 0x100fff60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffed8u>>(type);
}

bool GerudoQueenBattle::init_(sead::Heap* heap) {
    const u32 global_obj = botw::global_at<be<u32>, 0x104809b8u>();
    const u32 alloc_res =
        botw::abi::call<u32>(0x0308e5b4u, ptrFromGuest<void>(global_obj + 0x15cu), heap, 4u);
    if (alloc_res == 0u) {
        fieldAt<be<u32>>(this, 0xe4u) = 0u;
        botw::abi::call<void>(0x02b2c200u, nullptr);
    } else {
        const u32 base = alloc_res + static_cast<u32>(botw::global_at<be<u32>, 0x104809b8u>());
        void* arr = botw::abi::call<void*>(0x0420cb94u, ptrFromGuest<void>(base), 3u, 0x74u,
                                           0x0312496cu, 0u);
        fieldAt<gptr<void>>(this, 0xe4u) = arr;
        botw::abi::call<void>(0x02b2c200u, arr);
    }

    for (u32 i = 0; i < 3u; ++i) {
        const u32 elem_addr = static_cast<u32>(fieldAt<be<u32>>(this, 0xe4u)) + i * 0x74u;
        botw::abi::call<void>(0x0379888cu, rawPtr(mActor), ptrFromGuest<void>(elem_addr), 0u);
    }

    botw::abi::call<void>(0x02b2c298u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u)),
                          rawPtr(fieldAt<gptr<void>>(this, 0xe4u)), 1u);
    auto& actor_flags = fieldAt<be<u32>>(rawPtr(mActor), 0x364u);
    actor_flags = static_cast<u32>(actor_flags) | 0x2000u;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        botw::GuestLocal<GerudoSpawnPack> pack;
        pack->header = 0u;
        pack->tail_str = rodataStr<0x100fff80u>("");
        botw::abi::call<void>(0x031f9818u, pack->inner);

        botw::GuestLocal<sead::Vector3f> scale;
        const u32 scale_xz = botw::global_at<be<u32>, 0x1010001cu>();
        const u32 scale_y = botw::global_at<be<u32>, 0x1010002cu>();
        fieldAt<be<u32>>(scale.ptr(), 0x0u) = scale_xz;
        fieldAt<be<u32>>(scale.ptr(), 0x4u) = scale_y;
        fieldAt<be<u32>>(scale.ptr(), 0x8u) = scale_xz;
        botw::GuestLocal<sead::SafeString> key_scale(sead::SafeString::fromGuestAddr(0x10100038u));
        botw::abi::call<void>(0x031f9870u, pack->inner, scale.ptr(), key_scale.ptr(), 12u, 4u);

        botw::GuestLocal<sead::Vector3f> pos;
        const void* actor = rawPtr(mActor);
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
        botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x1010003bu));
        botw::abi::call<void>(0x031f9870u, pack->inner, pos.ptr(), key_pos.ptr(), 12u, 4u);

        botw::GuestLocal<sead::SafeString> key_name(sead::SafeString::fromGuestAddr(0x10100034u));
        botw::GuestLocal<sead::SafeString> actor_name(sead::SafeString::fromGuestAddr(0x10100050u));
        actor_name->callAssureTermination();
        const char* const name_str = actor_name->cstr();
        actor_name->callAssureTermination();
        const u8 term = botw::global_at<u8, 0x10263a00u>();
        s32 len = 0;
        const char* p = actor_name->cstr();
        while (static_cast<u8>(*p) != term) {
            ++len;
            ++p;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        botw::abi::call<void>(0x031f9870u, pack->inner, name_str, key_name.ptr(),
                              static_cast<u32>(len + 1), 5u);

        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        void* ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
        void* sub_ctx = rawPtr(fieldAt<gptr<void>>(ctx, 0x10u));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, rodataStr<0x10100040u>(""),
                                               sub_ctx, pack.ptr(), 1u, 0u);
        botw::abi::call<void>(0x0378dce8u, &fieldAt<u8>(this, 0x2cu), spawned, 0u);
        if (botw::abi::call<u32>(0x0378da88u, &fieldAt<u8>(this, 0x2cu)) == 0u) {
            return false;
        }
    }

    void* cloth = botw::abi::call<void*>(0x03362fccu,
                                         rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u)), heap);
    fieldAt<gptr<void>>(this, 0x50u) = cloth;
    return cloth != nullptr;
}

void GerudoQueenBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c244u>())) {
        botw::abi::call<void>(0x0264ed54u, this, mgr);
        botw::abi::call<void>(0x0264f170u, this, mgr);
    }

    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    auto* actor_bytes = static_cast<u8*>(static_cast<void*>(rawPtr(mActor)));
    botw::abi::call<void>(0x03c6fe5cu, actor_bytes + 0x1F8u, self_bytes + 0x58u);

    if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
        botw::abi::call<void>(0x0344e6a0u, phys, self_bytes + 0x88u);

    void* rider = botw::abi::call<void*>(0x0378af4cu, rawPtr(mActor));
    if (void* casted_rider = dynamicCast<ActorTypeNode>(rider, 0xE8u)) {
        if (!botw::abi::call<bool>(0x0378da58u, self_bytes + 0x2Cu, casted_rider)) {
            botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0);
            botw::abi::call<void>(0x0378a374u, casted_rider, 0);
        }
    }

    botw::GuestLocal<ActorAcquireHandle> handle;
    if (fieldAt<be<s32>>(this, 0x30u) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* mgr = rawPtr(fieldAt<gptr<void>>(this, 0x2Cu));
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr,
                                              static_cast<u32>(fieldAt<be<u32>>(this, 0x30u)),
                                              fieldAt<u8>(this, 0x34u));
        if (target) {
            void* casted = dynamicCast<ActorTypeNode>(target, 0xE8u);
            botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), casted);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x030e5958u, handle.ptr(), rawPtr(mActor), 0);
    botw::abi::call<void>(0x030e88a0u, handle.ptr(), rawPtr(mActor));

    void* sub80 = rawPtr(fieldAt<gptr<void>>(this, 0x50u));
    fieldAt<gptr<ksys::act::Actor>>(sub80, 0x04u) = mActor;

    botw::GuestCString safety_cs("SafetyZone");
    const u64 elink_handle = botw::abi::call<u64>(0x031abb78u, rawPtr(mActor), safety_cs.cstr());
    fieldAt<be<u32>>(this, 0x24u) = static_cast<u32>(elink_handle >> 32);
    fieldAt<be<u32>>(this, 0x28u) = static_cast<u32>(elink_handle & 0xFFFFFFFFu);

    if (void* sub944 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3B0u)))
        fieldAt<be<u16>>(sub944, 0x26u) = fieldAt<be<u16>>(sub944, 0x26u) | 1u;

    fieldAt<be<f32>>(this, 0xB8u) = 1.0f;
    fieldAt<be<f32>>(this, 0xBCu) = 1.0f;
    fieldAt<be<f32>>(this, 0xC0u) = 0.2f;
    const f32 retire = *mRetireFrame_s;
    fieldAt<be<bool>>(this, 0x54u) = false;
    fieldAt<be<f32>>(this, 0xD8u) = retire;
    fieldAt<be<f32>>(this, 0xDCu) = retire;
    fieldAt<be<f32>>(this, 0xE0u) = -1.0f;
    fieldAt<be<bool>>(this, 0x55u) = false;

    botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
    if (void* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xE8u))
        fieldAt<be<u32>>(npc, 0xB94u) = 0u;

    botw::abi::call<void>(0x0264f278u, this);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void GerudoQueenBattle::calc_() {
    botw::abi::call<void>(0x0264f5bcu, this);

    if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x38)) == 0u) {
        void* boss_mgr = detail::readGlobalPtr(0x1047c244u);
        if (boss_mgr == nullptr || botw::abi::call<u32>(0x0264ed54u, this, boss_mgr) == 0u)
            return;
    }

    if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x44)) == 0u) {
        if (void* boss_mgr = detail::readGlobalPtr(0x1047c244u))
            botw::abi::call<void>(0x0264f170u, this, boss_mgr);
    }

    if (detail::readField<u8>(this, 0x55) != 0u) {
        const u32 target_valid = botw::abi::call<u32>(0x0378db34u, detail::fieldPtr(this, 0x38));
        void* tether = detail::readPtr(this, 0x50);
        if (target_valid == 0u || detail::readField<u32>(tether, 0x18) == 0u) {
            botw::abi::call<void>(0x03364334u, tether);
            detail::writeField<u8>(this, 0x55, 0u);
            return;
        }
    }

    if (detail::readField<u8>(this, 0x54) == 0u) {
        detail::writeField<u8>(this, 0x54, 1u);
        void* actor = detail::ptrOf(mActor);
        if (botw::abi::call<void*>(0x0378af4cu, actor) != nullptr)
            return;

        botw::GuestLocal<ActorAcquireHandle> handle;
        handle->flag0 = 0u;
        handle->ptr4 = 0u;
        handle->flag8 = 0u;
        if (detail::readField<s32>(this, 0x30) == -1) {
            botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), nullptr);
        } else {
            void* link_mgr = detail::readPtr(this, 0x2c);
            void* lock = botw::abi::call<void*>(0x0378d87cu, link_mgr);
            void* target = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(this, 0x2c),
                                                  detail::readField<u32>(this, 0x30),
                                                  detail::readField<u8>(this, 0x34));
            if (target != nullptr) {
                void* casted = dynamicCast<ActorTypeNode>(target, 0xe8u);
                botw::abi::call<void*>(0x031f9dc0u, handle.ptr(), casted);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }
        botw::abi::call<void>(0x030e5958u, handle.ptr(), detail::ptrOf(mActor), 0u);
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return;
    }

    if (detail::readField<u8>(this, 0x55) == 0u) {
        detail::writeField<u8>(this, 0x55, 1u);
        botw::abi::call<void>(0x03363d20u, detail::readPtr(this, 0x50));
    }
    botw::abi::call<void>(0x033637f8u, detail::readPtr(this, 0x50),
                          detail::readPtr(detail::ptrOf(mActor), 0x394), 1u);

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 k_zero = detail::readGlobal<f32>(0x10100020u);
    if (phys != nullptr) {
        botw::GuestLocal<LocalStorage<0x30u>> target_mtx;
        botw::abi::call<void>(0x03488a30u, detail::readPtr(detail::readPtr(this, 0x50), 0x08),
                              target_mtx.ptr());
        const f32 blend_t = detail::readField<f32>(this, 0xb8);
        const f32 k_one = detail::readGlobal<f32>(0x1010001cu);
        if (blend_t < k_one) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xb8));
            const f32 updated_t = detail::readField<f32>(this, 0xb8);
            botw::abi::call<void>(0x02054accu, detail::fieldPtr(this, 0x58),
                                  detail::fieldPtr(this, 0x88), target_mtx.ptr(), updated_t);
            const f32 base_x = detail::readField<f32>(this, 0x94);
            const f32 base_y = detail::readField<f32>(this, 0xa4);
            const f32 base_z = detail::readField<f32>(this, 0xb4);
            const f32 dst_x = detail::readField<f32>(target_mtx.ptr(), 0x0c);
            const f32 dst_y = detail::readField<f32>(target_mtx.ptr(), 0x1c);
            const f32 dst_z = detail::readField<f32>(target_mtx.ptr(), 0x2c);
            detail::writeField<f32>(this, 0x64, std::fmaf(dst_x - base_x, updated_t, base_x));
            detail::writeField<f32>(this, 0x74, std::fmaf(dst_y - base_y, updated_t, base_y));
            detail::writeField<f32>(this, 0x84, std::fmaf(dst_z - base_z, updated_t, base_z));
        } else {
            botw::abi::call<void>(0x03c6fe5cu, target_mtx.ptr(), detail::fieldPtr(this, 0x58));
        }
        botw::abi::call<void>(0x0344b07cu, phys, detail::fieldPtr(this, 0x58));

        botw::GuestLocal<sead::Vector3f> dir_out;
        botw::abi::call<void>(0x0344a890u, phys, dir_out.ptr());
        const u32 dir_x_bits = detail::readField<u32>(dir_out.ptr(), 0x0);
        const u32 dir_z_bits = detail::readField<u32>(dir_out.ptr(), 0x8);
        const f32 target_yaw = botw::abi::call<f32>(0x04210e90u, detail::bitsToFloat(dir_x_bits),
                                                    detail::bitsToFloat(dir_z_bits));

        const f32 k_half = detail::readGlobal<f32>(0x10100028u);
        const f32 k_three = detail::readGlobal<f32>(0x1010002cu);
        void* actor_front_src = detail::ptrOf(mActor);
        f32 fx = detail::readField<f32>(actor_front_src, 0x200);
        f32 fy = detail::readField<f32>(actor_front_src, 0x210);
        f32 fz = detail::readField<f32>(actor_front_src, 0x220);
        const f32 front_sq_len = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (front_sq_len > k_zero) {
            const f32 inv_front = invSqrtWithConstants(front_sq_len, k_half, k_three);
            fx *= inv_front;
            fy *= inv_front;
            fz *= inv_front;
        }
        const f32 horiz_sq_len = std::fmaf(fx, fx, fz * fz);
        const f32 horiz_check =
            (horiz_sq_len > k_zero)
                ? (invSqrtWithConstants(horiz_sq_len, k_half, k_three) * horiz_sq_len)
                : (k_zero * horiz_sq_len);

        f32 current_yaw = 0.0f;
        if (horiz_check == k_zero) {
            void* actor_side_src = detail::ptrOf(mActor);
            f32 rx = detail::readField<f32>(actor_side_src, 0x1fc);
            f32 ry = detail::readField<f32>(actor_side_src, 0x20c);
            f32 rz = detail::readField<f32>(actor_side_src, 0x21c);
            const f32 side_sq_len = std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry));
            if (side_sq_len > k_zero) {
                const f32 inv_side = invSqrtWithConstants(side_sq_len, k_half, k_three);
                rx *= inv_side;
                ry *= inv_side;
                rz *= inv_side;
            }
            current_yaw = botw::abi::call<f32>(0x04210e90u, rx, rz);
        } else {
            current_yaw = botw::abi::call<f32>(0x04210e90u, fx, fz);
        }
        const f32 yaw_scale = detail::readGlobal<f32>(0x101000e4u);
        const f32 yaw_delta = (target_yaw - current_yaw) * yaw_scale;
        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              yaw_delta);
    }

    const u32 timer_reset_bits = detail::readGlobal<u32>(0x101000e8u);
    const u32 neg_one_bits = detail::readGlobal<u32>(0x101000b4u);
    if (detail::readField<u8>(this, 0xc4) != 0u) {
        const u32 cmd = detail::readField<u32>(this, 0xc8);
        detail::writeField<u8>(this, 0xc4, 0u);
        if (cmd >= 0x08000086u && cmd <= 0x0800008cu) {
            const u32 table_entry = detail::readGlobal<u32>(0x10100100u + (cmd - 0x08000086u) * 4u);
            aiChangeChildRaw(this, detail::globalPtr<const char>(table_entry), nullptr);
        }
        detail::writeField<u32>(this, 0xd0, timer_reset_bits);
        detail::writeField<u32>(this, 0xcc, timer_reset_bits);
        detail::writeField<u32>(this, 0xd4, neg_one_bits);
        return;
    }

    botw::GuestLocal<sead::SafeString> child_key(sead::SafeString::fromGuestAddr(0x101000f8u));
    if (botw::abi::call<u32>(0x037b82e8u, this, child_key.ptr()) != 1u) {
        const f32 wait_timer = detail::readField<f32>(this, 0xcc);
        const f32 wait_limit = detail::readGlobal<f32>(0x101000ecu);
        if (wait_timer > wait_limit) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xcc));
        } else {
            if (botw::abi::call<u32>(0x0264f6f4u, this) == 0u) {
                botw::abi::call<void>(0x0264f278u, this);
                return;
            }
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x1010011cu), nullptr);
            detail::writeField<u32>(this, 0xd4, neg_one_bits);
            detail::writeField<u32>(this, 0xcc, timer_reset_bits);
            detail::writeField<u32>(this, 0xd0, timer_reset_bits);
            return;
        }
    }

    void* gdm = detail::readGlobalPtr(0x1046d5b0u);
    if (gdm == nullptr)
        return;

    bool any_flag_set = false;
    for (u32 i = 0u; i < 4u; ++i) {
        const char* prefix_cstr = nullptr;
        if (auto* prefix_str = detail::globalPtr<sead::SafeString>(0x104d95c4u)) {
            prefix_str->callAssureTermination();
            prefix_cstr = prefix_str->cstr();
        }
        const u32 suffix_addr = 0x104d95f0u + (i < 4u ? i * 8u : 0u);
        const char* suffix_cstr = nullptr;
        if (auto* suffix_str = detail::globalPtr<sead::SafeString>(suffix_addr)) {
            suffix_str->callAssureTermination();
            suffix_cstr = suffix_str->cstr();
        }

        botw::GuestLocal<sead::FixedSafeString<32>> flag_name;
        botw::abi::call<void>(0x0265064cu, flag_name.ptr(),
                              detail::globalPtr<const char>(0x101000f0u), prefix_cstr, suffix_cstr);
        botw::GuestLocal<be<u32>> flag_value;
        *flag_value = 0u;
        void* flag_mgr = detail::readPtr(detail::readPtr(gdm, 0x710), 0x0);
        const u8 flag_mode = detail::readField<u8>(gdm, 0x714);
        botw::abi::call<void>(0x0320fadcu, flag_mgr, flag_value.ptr(), flag_name.ptr(), flag_mode,
                              1u);
        if (static_cast<u32>(*flag_value) != 0u) {
            any_flag_set = true;
            break;
        }
    }
    if (!any_flag_set)
        return;

    botw::GuestLocal<ActorAcquireHandle> player_handle;
    player_handle->flag8 = 0u;
    player_handle->flag0 = 0u;
    player_handle->ptr4 = 0u;
    botw::abi::call<void>(0x02d41c94u, player_handle.ptr());
    const u32 player_flag_set = botw::abi::call<u32>(0x02d3e344u, player_handle.ptr());
    botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);

    if (player_flag_set == 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xd8));
        if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0xd8), k_zero) != 0u)
            botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
    } else {
        const f32 retire = static_cast<f32>(*detail::ptrOf(mRetireFrame_s));
        const f32 cur_retire_timer = detail::readField<f32>(this, 0xd8);
        if (cur_retire_timer < retire) {
            const u32 retire_bits = detail::readField<u32>(detail::ptrOf(mRetireFrame_s), 0x0);
            detail::writeField<u32>(this, 0xdc, retire_bits);
            detail::writeField<u32>(this, 0xd8, retire_bits);
            detail::writeField<u32>(this, 0xe0, neg_one_bits);
        }
        botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    }
}

void GerudoQueenBattle::loadParams_() { getStaticParam(&mRetireFrame_s, "RetireFrame"); }

BOTW_EXPORT(0x0264e2b0, &GerudoQueenBattle::construct);
BOTW_EXPORT(0x0264e6ac, &GerudoQueenBattle::init_);
BOTW_EXPORT(0x0264f288, &GerudoQueenBattle::enter_);
BOTW_EXPORT(0x0264f818, &GerudoQueenBattle::calc_);
BOTW_EXPORT(0x0265012c, &GerudoQueenBattle::loadParams_);
BOTW_EXPORT(0x02650ad4, &GerudoQueenBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
