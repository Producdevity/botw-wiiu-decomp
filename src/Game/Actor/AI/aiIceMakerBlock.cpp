// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIceMakerBlock.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;
constexpr u32 kWorldMgrAddr = 0x1047c258u;
constexpr u32 kChildName2f40Addr = 0x10112f40u;
constexpr u32 kZeroVecAddr = 0x10549dd0u;

f32 invSqrtIceMaker(f32 x, f32 three, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

bool isIceMakerChild(const IceMakerBlock* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

} // namespace

IceMakerBlock* IceMakerBlock::construct(IceMakerBlock* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<IceMakerBlock*>(kOperatorNew, 0xf8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10112fb8u);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x10112e08u;
    fieldAt<be<u32>>(self, 0x30u) = 0x10112f90u;
    fieldAt<be<u32>>(self, 0x34u) = 0u;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0u;

    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x59u) = 1u;
    fieldAt<u8>(self, 0x5au) = 0u;
    fieldAt<u8>(self, 0x5bu) = 0u;
    fieldAt<u8>(self, 0x5cu) = 0u;

    botw::abi::call<void>(0x039886b4u, reinterpret_cast<u8*>(self) + 0x60u);
    botw::abi::call<void>(0x039886b4u, reinterpret_cast<u8*>(self) + 0x80u);

    const u32 v_a0 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e70u>());
    const u32 v_a4 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e74u>());
    fieldAt<be<u32>>(self, 0xa0u) = v_a0;
    fieldAt<be<u32>>(self, 0xa4u) = v_a4;
    fieldAt<be<u32>>(self, 0xa8u) = v_a0;

    const u32 v_ac = static_cast<u32>(botw::global_at<be<u32>, 0x10112e78u>());
    fieldAt<be<u32>>(self, 0xacu) = v_ac;
    fieldAt<be<u32>>(self, 0xb0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e7cu>());
    fieldAt<be<u32>>(self, 0xb4u) = v_ac;
    fieldAt<be<u32>>(self, 0xb8u) = v_ac;
    fieldAt<be<u32>>(self, 0xbcu) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e80u>());
    fieldAt<be<u32>>(self, 0xc0u) = v_ac;

    const u32 v_c4 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e84u>());
    fieldAt<be<u32>>(self, 0xc4u) = v_c4;
    fieldAt<be<u32>>(self, 0xc8u) = v_c4;
    fieldAt<be<u32>>(self, 0xccu) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e88u>());

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0xd0u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xd4u) = 0x08000083u;
    fieldAt<u8>(self, 0xd8u) = 0u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x10112dd8u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x10112df0u;
    fieldAt<u8>(self, 0xe0u) = 1u;
    fieldAt<be<u32>>(self, 0xe4u) = 0xffffffffu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xe8u);
    fieldAt<be<u32>>(self, 0xf4u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void IceMakerBlock::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<u8, 0x0c>> block_params;
    botw::abi::call<void>(0x026cd08cu, block_params.ptr(), this);
    botw::abi::call<void>(0x026cd9e4u, this);
    botw::abi::call<void>(0x026cdab4u, this);

    void* world_mgr = detail::readGlobalPtr(kWorldMgrAddr);
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot = detail::readGlobal<u32>(kCoreSlotTableAddr + core_id * 4u);
    const u32 slot_idx = (slot < 3u) ? slot : 0u;
    void* dt_ptr = detail::readPtr(world_mgr, 0xc0 + static_cast<s32>(slot_idx * 4u));
    const f32 dt = detail::readField<f32>(dt_ptr, 0);

    const u32 is_melting = botw::abi::call<u32>(0x026cdb40u, this);
    const f32 cur_life = detail::readField<f32>(this, 0xcc);
    const f32 min_life = detail::readGlobal<f32>(0x10112e70u);
    if (is_melting != 0u) {
        const f32 next_life = cur_life - dt;
        detail::writeField<f32>(this, 0xcc, next_life);
        if (!(next_life > min_life))
            detail::writeField<u8>(this, 0x58, 1u);
    } else {
        const f32 sum = cur_life + dt;
        const f32 max_life = detail::readGlobal<f32>(0x10112f14u);
        const f32 clamped = (sum - max_life >= 0.0f) ? max_life : sum;
        detail::writeField<f32>(this, 0xcc, clamped);
    }

    if (botw::abi::call<u32>(0x02953498u, actor, 0x3bu, 0u, 0u, 0u) != 0u)
        botw::abi::call<void>(0x026cdd60u, this, detail::readGlobal<f32>(0x10112e84u));

    if (detail::readField<u8>(this, 0x58) != 0u) {
        if (detail::vcallAt<void*>(actor, 0xe8, 0x43c) != nullptr) {
            void* sub_comp = detail::vcallAt<void*>(actor, 0xe8, 0x43c);
            detail::writeField<u32>(sub_comp, 0x04, 1u);
        }
        botw::abi::call<void>(0x037970d4u, actor, 0u);
        return;
    }

    if (detail::readField<u8>(this, 0x5b) != 0u) {
        detail::writeField<u8>(this, 0x5b, 0u);
        for (u32 i = 0u; i < 2u; ++i) {
            botw::abi::call<void>(0x03485f68u,
                                  detail::readPtr(this, 0x40 + static_cast<s32>(i * 4u)));
        }
    }

    const bool is_active = isIceMakerChild(this, kChildName2f40Addr);
    const f32 eps_f = detail::readGlobal<f32>(0x10112f20u);
    if (is_active) {
        botw::abi::call<void>(0x026cde98u, this);
        botw::abi::call<void>(0x026cd664u, this, block_params.ptr());
        botw::GuestLocal<std::array<u32, 3>> target_pos;
        botw::abi::call<void>(0x026cd438u, target_pos.ptr(), this,
                              detail::readField<f32>(block_params.ptr(), 0x0));
        botw::GuestLocal<std::array<u8, 0x30>> rot_mtx;
        botw::abi::call<void>(0x026cd4ccu, this, rot_mtx.ptr(),
                              detail::readField<f32>(block_params.ptr(), 0x4));

        if (detail::readField<f32>(block_params.ptr(), 0x4) >
            detail::readGlobal<f32>(0x10112f00u)) {
            const f32 actor_x = detail::readField<f32>(actor, 0x204);
            const f32 actor_y = detail::readField<f32>(actor, 0x214);
            const f32 actor_z = detail::readField<f32>(actor, 0x224);
            const f32 top_x = detail::readField<f32>(rot_mtx.ptr(), 0x0c);
            const f32 top_y = detail::readField<f32>(rot_mtx.ptr(), 0x1c);
            const f32 top_z = detail::readField<f32>(rot_mtx.ptr(), 0x2c);

            const f32 dx = top_x - actor_x;
            const f32 dy = top_y - actor_y;
            const f32 dz = top_z - actor_z;
            const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));

            f32 dir_x = dx;
            f32 dir_y = dy;
            f32 dir_z = dz;
            f32 len = sq_len;
            if (sq_len > eps_f) {
                const f32 three = detail::readGlobal<f32>(0x10112e78u);
                const f32 half = detail::readGlobal<f32>(0x10112e7cu);
                const f32 inv = invSqrtIceMaker(sq_len, three, half);
                len = sq_len * inv;
                dir_x = dx * inv;
                dir_y = dy * inv;
                dir_z = dz * inv;
            }

            const f32 step1 = detail::readGlobal<f32>(0x10112f38u) * len;
            botw::GuestLocal<std::array<f32, 3>> ray_start;
            detail::writeField<f32>(ray_start.ptr(), 0x0, actor_x + dir_x * step1);
            detail::writeField<f32>(ray_start.ptr(), 0x4, actor_y + dir_y * step1);
            detail::writeField<f32>(ray_start.ptr(), 0x8, actor_z + dir_z * step1);

            const f32 k2 = detail::readGlobal<f32>(0x10112f3cu);
            botw::GuestLocal<std::array<f32, 3>> ray_end;
            detail::writeField<f32>(ray_end.ptr(), 0x0, top_x + (dir_x * k2) * dt);
            detail::writeField<f32>(ray_end.ptr(), 0x4, top_y + (dir_y * k2) * dt);
            detail::writeField<f32>(ray_end.ptr(), 0x8, top_z + (dir_z * k2) * dt);

            const u32 active_idx = detail::readField<u32>(this, 0x54);
            void* active_body = detail::readPtr(
                this, 0x40 + static_cast<s32>((active_idx < 2u ? active_idx : 0u) * 4u));
            if (botw::abi::call<u32>(0x026ce404u, this, active_body, ray_start.ptr(), ray_end.ptr(),
                                     rot_mtx.ptr()) == 0u) {
                detail::writeField<u8>(this, 0x5a, 0u);
                botw::abi::call<void>(0x026ce6f0u, this, detail::readField<f32>(this, 0xc4));
            } else {
                botw::abi::call<void>(0x026ce6f0u, this, eps_f);
                if (detail::readField<u8>(this, 0x5a) != 0u) {
                    for (u32 i = 0u; i < 2u; ++i) {
                        botw::abi::call<void>(
                            0x03485f68u, detail::readPtr(this, 0x40 + static_cast<s32>(i * 4u)));
                    }
                    botw::abi::call<void>(0x026ce740u, this);
                    return;
                }
                detail::writeField<u8>(this, 0x5a, 1u);
            }
        }

        for (u32 i = 0u; i < 2u; ++i) {
            void* body = detail::readPtr(this, 0x40 + static_cast<s32>(i * 4u));
            if (botw::abi::call<u32>(0x03485c18u, body) == 0u)
                continue;
            const void* cur_pos = botw::abi::call<const void*>(0x03490e00u, body);
            const bool same = (detail::readField<f32>(cur_pos, 0x0) ==
                               detail::readField<f32>(target_pos.ptr(), 0x0)) &&
                              (detail::readField<f32>(cur_pos, 0x4) ==
                               detail::readField<f32>(target_pos.ptr(), 0x4)) &&
                              (detail::readField<f32>(cur_pos, 0x8) ==
                               detail::readField<f32>(target_pos.ptr(), 0x8));
            if (!same && i == detail::readField<u32>(this, 0x54))
                botw::abi::call<void>(0x03490d80u, body, target_pos.ptr());
            botw::abi::call<void>(0x03489a80u, body, rot_mtx.ptr(), eps_f);
        }

        const u32 cur_idx = detail::readField<u32>(this, 0x54);
        detail::writeField<u32>(this, 0x54, cur_idx == 0u ? 1u : 0u);
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            detail::writeField<u8>(this, 0x5b, 1u);
            botw::abi::call<void>(0x026ce888u, this);
            return;
        }
    }

    void* sub_3a0 = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
    if (isIceMakerChild(this, kChildName2f40Addr)) {
        void* body_f4 = detail::readPtr(actor, 0xf4);
        if (sub_3a0 != nullptr)
            botw::abi::call<void>(0x034c07e4u, sub_3a0, 0u);
        if (body_f4 != nullptr) {
            u8* zero_vec = botw::global_ptr_at<u8, kZeroVecAddr>();
            botw::abi::call<void>(0x03489868u, body_f4, zero_vec, eps_f);
            botw::abi::call<void>(0x03489708u, body_f4, zero_vec, eps_f);
        }
        if (botw::abi::call<u32>(0x026ce908u, this) != 0u) {
            detail::writeField<u8>(this, 0x59, 1u);
            return;
        }
        if (detail::readField<u8>(this, 0x59) != 0u && detail::readField<u8>(this, 0x58) == 0u) {
            detail::writeField<u8>(this, 0x59, 0u);
            return;
        }
        botw::abi::call<void>(0x026ce740u, this);
        return;
    }

    if (detail::readField<u8>(this, 0x58) == 0u && botw::abi::call<u32>(0x026cedf0u, this) != 0u) {
        botw::abi::call<void>(0x026ce740u, this);
        return;
    }
    if (botw::abi::call<u32>(0x026ce908u, this) != 0u) {
        detail::writeField<u8>(this, 0x59, 1u);
        if (sub_3a0 != nullptr)
            botw::abi::call<void>(0x034c07e4u, sub_3a0, 1u);
        return;
    }
    if (detail::readField<u8>(this, 0x59) != 0u && detail::readField<u8>(this, 0x58) == 0u) {
        detail::writeField<u8>(this, 0x59, 0u);
        return;
    }
    botw::abi::call<void>(0x026ce740u, this);
}

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

bool IceMakerBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6a8u, 0x1048c6a4u, 0x10112d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112d20u>>(type);
}

BOTW_EXPORT(0x026cc508, &IceMakerBlock::construct);
BOTW_EXPORT(0x026cef44, &IceMakerBlock::calc_);
BOTW_EXPORT(0x026cf974, &IceMakerBlock::loadParams_);

BOTW_EXPORT(0x026cffc8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d01d4, &IceMakerBlock::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
