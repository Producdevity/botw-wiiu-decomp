// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLargeDamage.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

constexpr u32 kPlayerLargeDmgSafeStrVtbl = 0x10263910u;
constexpr u32 kPlayerLargeDmgStrSpecialCat6 = 0x101d34d4u;
constexpr u32 kPlayerLargeDmgStrStateA = 0x101d34ccu;
constexpr u32 kPlayerLargeDmgStrStateB = 0x101d34e0u;
constexpr u32 kPlayerLargeDmgTerminatorAddr = 0x10263a00u;
constexpr u32 kPlayerLargeDmgMaxStrCmpLen = 0x80001u;
constexpr u32 kPlayerLargeDmgTypeGuard = 0x10485cd8u;
constexpr u32 kPlayerLargeDmgTypeNode = 0x10485cdcu;
constexpr u32 kPlayerLargeDmgTypeName = 0x101d327cu;

f32 invSqrtLargeDmg(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, value, -three) * half_est;
}

f32 s32ToF32ViaBiasLargeDmg(u32 value) {
    const u64 biased_bits = (0x43300000ull << 32) | static_cast<u64>(value ^ 0x80000000u);
    const f64 biased = std::bit_cast<f64>(biased_bits);
    const f64 bias = detail::readGlobal<f64>(0x101d34b0u);
    return static_cast<f32>(biased - bias);
}

bool safeStringEqualsLargeDmg(const void* lhs, const void* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const u32 lhs_ea = detail::readField<u32>(lhs, 0x0);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const u32 rhs_ea = detail::readField<u32>(rhs, 0x0);
    if (lhs_ea == rhs_ea)
        return true;
    const u8 terminator = detail::readGlobal<u8>(kPlayerLargeDmgTerminatorAddr);
    const void* lhs_ptr = detail::globalPtr(lhs_ea);
    const void* rhs_ptr = detail::globalPtr(rhs_ea);
    for (u32 i = 0; i < kPlayerLargeDmgMaxStrCmpLen; ++i) {
        const u8 lc = detail::readField<u8>(lhs_ptr, static_cast<s32>(i));
        const u8 rc = detail::readField<u8>(rhs_ptr, static_cast<s32>(i));
        if (lc != rc)
            return false;
        if (lc == terminator)
            return true;
    }
    return false;
}

bool matchesGlobalDamageNameLargeDmg() {
    botw::GuestLocal<std::array<be<u32>, 2>> expected{};
    (*expected)[0] = kPlayerLargeDmgStrSpecialCat6;
    (*expected)[1] = kPlayerLargeDmgSafeStrVtbl;
    void* current = botw::abi::call<void*>(0x02c4fe90u);
    return safeStringEqualsLargeDmg(current, expected.ptr());
}

u32 acquireActorLinkLargeDmg(void* acc, const void* handle_src) {
    const s32 handle_idx = detail::readField<s32>(handle_src, 0x4);
    if (handle_idx == -1) {
        return botw::abi::call<u32>(0x031f9dc0u, acc, static_cast<void*>(nullptr));
    }
    void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readField<u32>(handle_src, 0x0));
    const u8 handle_gen = detail::readField<u8>(handle_src, 0x8);
    void* target = botw::abi::call<void*>(0x0378d8dcu, detail::readField<u32>(handle_src, 0x0),
                                          detail::readField<s32>(handle_src, 0x4), handle_gen);
    u32 acquired = 0u;
    if (target != nullptr) {
        if (detail::readGlobal<u32>(kPlayerLargeDmgTypeGuard) == 0u) {
            detail::writeGlobal<u32>(kPlayerLargeDmgTypeGuard, 1u);
            detail::writeGlobal<u32>(kPlayerLargeDmgTypeNode, kPlayerLargeDmgTypeName);
        }
        if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(kPlayerLargeDmgTypeNode)) ==
            0u) {
            target = nullptr;
        }
        acquired = botw::abi::call<u32>(0x031f9dc0u, acc, target);
    }
    if (lock != nullptr) {
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    return acquired;
}

f32 readParamF32LargeDmg(const void* self, s32 offset) {
    return detail::readField<f32>(detail::readPtr(self, offset), 0x0);
}

u32 readParamU32LargeDmg(const void* self, s32 offset) {
    return detail::readField<u32>(detail::readPtr(self, offset), 0x0);
}

void writeKnockbackParamsLargeDmg(void* actor, f32 knockback) {
    detail::writeField<f32>(actor, 0x1af0, knockback);
    detail::writeField<f32>(actor, 0x1ae4, knockback);
    detail::writeField<f32>(actor, 0x1ae8, knockback);
}

void initActorLinkStorageLargeDmg(void* acc) {
    detail::writeField<u8>(acc, 0x0, 0u);
    detail::writeField<u32>(acc, 0x4, 0u);
    detail::writeField<u8>(acc, 0x8, 0u);
}

void setRayMaskBitLargeDmg(void* ray, u32 bit) {
    botw::GuestLocal<be<u32>> bit_arg(bit);
    botw::abi::call<void>(0x034c9b4cu, ray, bit_arg.ptr());
}

} // namespace

bool PlayerLargeDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffa0u, 0x10491040u, 0x101d329cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d328cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d326cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d325cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d324cu>>(type);
}

bool PlayerLargeDamage::isChangeable() const { return false; }

void PlayerLargeDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    u32 flags_8dc = detail::readField<u32>(actor, 0x8dc);
    u32 saved_flag19 = 0u;
    botw::GuestLocal<std::array<be<u32>, 12>> mtx_dc{};

    if (((flags_8dc >> 19) & 1u) != 0u) {
        saved_flag19 = 1u;
        void* phys_init = botw::abi::call<void*>(0x037966a8u, actor);
        if (phys_init != nullptr) {
            botw::abi::call<void>(0x0344e6a0u, phys_init, mtx_dc.ptr());
        }
        botw::abi::call<void>(0x03c6fe5cu, mtx_dc.ptr(),
                              detail::fieldPtr(detail::ptrOf(mActor), 0x1568));
        actor = detail::ptrOf(mActor);
        flags_8dc = detail::readField<u32>(actor, 0x8dc);
    }

    const u32 is_flag17 = (flags_8dc >> 17) & 1u;
    const u32 is_flag20 = (flags_8dc >> 20) & 1u;
    const u32 vcall_63c = detail::vcallAt<u32>(actor, 0xe8, 0x63c);

    actor = detail::ptrOf(mActor);
    const u32 is_flag7 = (detail::readField<u32>(actor, 0x8e8) >> 7) & 1u;
    botw::abi::call<void>(0x02c64378u, this, params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x80000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x1u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x80u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x80u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x2000u);

    void* dmg_info = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    if (dmg_info == nullptr)
        return;

    void* dmg_handle = detail::vcallAt<void*>(dmg_info, 0x1c, 0x124);
    botw::GuestLocal<detail::LocalStorage<0x0cu>> link_acc{};
    initActorLinkStorageLargeDmg(link_acc.ptr());
    acquireActorLinkLargeDmg(link_acc.ptr(), dmg_handle);
    if (botw::abi::call<u32>(0x030e0790u, link_acc.ptr(), 0x42b3ee7eu) != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x40000000u);
    }

    actor = detail::ptrOf(mActor);
    acquireActorLinkLargeDmg(link_acc.ptr(), detail::fieldPtr(actor, 0x2388));
    if (detail::readField<u32>(link_acc.ptr(), 0x4) != 0u &&
        botw::abi::call<u32>(0x030e0f04u, link_acc.ptr()) == 0u) {
        botw::GuestLocal<be<u32>> msg_tag(0x08000036u);
        void* target_id = botw::abi::call<void*>(0x030e0414u, link_acc.ptr());
        botw::abi::call<void>(0x030e9a28u, this, target_id, msg_tag.ptr(), 0u);
    }

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x100u);
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
            botw::abi::call<void>(0x0330556cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1f74));
            void* phys_check = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            if (phys_check != nullptr) {
                actor = detail::ptrOf(mActor);
                const f32 scale = detail::readGlobal<f32>(0x101d3498u);
                botw::GuestLocal<std::array<be<f32>, 3>> vel_scaled{};
                (*vel_scaled)[0] = detail::readField<f32>(actor, 0x25c) * scale;
                (*vel_scaled)[1] = detail::readField<f32>(actor, 0x260) * scale;
                (*vel_scaled)[2] = detail::readField<f32>(actor, 0x264) * scale;
                botw::abi::call<void>(0x0344ae90u, phys_check, vel_scaled.ptr());
            }
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x850, detail::readField<u32>(actor, 0x850) | 0x8u);
            botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u,
                                  0x1bu, 0u, 0u);
        }
    }

    const u32 c0_bits = detail::readGlobal<u32>(0x101d349cu);
    const f32 c0 = std::bit_cast<f32>(c0_bits);
    const u32 c1_bits = detail::readGlobal<u32>(0x101d34a0u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x12fc, c0_bits);
    detail::writeField<u32>(actor, 0x1300, c0_bits);
    detail::writeField<u32>(actor, 0x1304, c1_bits);

    botw::GuestLocal<detail::LocalStorage<0x20u>> dmg_buf{};
    detail::vcallAt<void>(dmg_info, 0x1c, 0x144, dmg_buf.ptr());
    const u32 dmg_cat = detail::vcallAt<u32>(dmg_info, 0x1c, 0x3c);
    bool is_special_cat6 = false;
    if (dmg_cat == 6u) {
        is_special_cat6 = matchesGlobalDamageNameLargeDmg();
    }

    const f32 c2 = detail::readGlobal<f32>(0x101d34a4u);
    const s32 dmg_type = detail::readField<s32>(dmg_buf.ptr(), 0x0);
    f32 knockback = c0;
    f32 upward = c0;

    if (is_special_cat6) {
        knockback = c0;
        upward = c0;
    } else if (dmg_type == 8) {
        knockback = readParamF32LargeDmg(this, 0x98);
        upward = readParamF32LargeDmg(this, 0x9c);
    } else if (dmg_type == 7) {
        knockback = readParamF32LargeDmg(this, 0x7c);
        upward = readParamF32LargeDmg(this, 0x80);
    } else if (dmg_type == 5) {
        if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x4c, 5u) != 0u) {
            knockback = readParamF32LargeDmg(this, 0x8c);
            upward = readParamF32LargeDmg(this, 0x90);
        } else {
            knockback = readParamF32LargeDmg(this, 0x60);
            upward = readParamF32LargeDmg(this, 0x64);
        }
    } else if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x44) == 20u) {
        const u32 param_bits = readParamU32LargeDmg(this, 0x5c);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1300, param_bits);
        detail::writeField<u32>(actor, 0x1304, c1_bits);
        detail::writeField<u32>(actor, 0x12fc, param_bits);
        knockback = readParamF32LargeDmg(this, 0x54);
        upward = readParamF32LargeDmg(this, 0x58);
    } else if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x44) == 27u) {
        const u32 param_bits = readParamU32LargeDmg(this, 0x5c);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1300, param_bits);
        detail::writeField<u32>(actor, 0x1304, c1_bits);
        detail::writeField<u32>(actor, 0x12fc, param_bits);
        knockback = readParamF32LargeDmg(this, 0xa4);
        upward = readParamF32LargeDmg(this, 0xa8);
    } else if (is_flag20 != 0u) {
        if (is_flag7 == 0u) {
            knockback = readParamF32LargeDmg(this, 0x70);
            upward = readParamF32LargeDmg(this, 0x74);
        } else {
            knockback = detail::readGlobal<f32>(0x101d34a8u);
            upward = c2;
        }
    } else {
        const u32 raw_amt = detail::vcallAt<u32>(dmg_info, 0x1c, 0x2c);
        const u32 cat_branch = detail::vcallAt<u32>(dmg_info, 0x1c, 0x3c);
        const f32 amt_f = s32ToF32ViaBiasLargeDmg(raw_amt);
        s32 base_off = 0x20;
        s32 slope_off = 0x30;
        s32 cap_off = 0x40;
        s32 up_off = 0x50;
        if (cat_branch == 0u) {
            base_off = 0x14;
            slope_off = 0x24;
            cap_off = 0x34;
            up_off = 0x44;
        } else if (cat_branch == 1u) {
            base_off = 0x18;
            slope_off = 0x28;
            cap_off = 0x38;
            up_off = 0x48;
        } else if (cat_branch == 2u) {
            base_off = 0x1c;
            slope_off = 0x2c;
            cap_off = 0x3c;
            up_off = 0x4c;
        }
        knockback = std::fmaf(amt_f, readParamF32LargeDmg(this, slope_off),
                              readParamF32LargeDmg(this, base_off));
        const f32 cap = readParamF32LargeDmg(this, cap_off);
        if (knockback > cap)
            knockback = cap;
        upward = readParamF32LargeDmg(this, up_off);
    }

    const f32 dmg_mult = botw::abi::call<f32>(0x02ae7a74u, dmg_info);
    knockback *= dmg_mult;
    actor = detail::ptrOf(mActor);
    writeKnockbackParamsLargeDmg(actor, knockback);

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys != nullptr) {
        botw::abi::call<void>(0x0344a3e8u, phys, 1u);
        const f32 scale = botw::abi::call<f32>(0x02d5fe98u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344e840u, phys, upward * scale);
        if (is_flag20 == 0u) {
            if (vcall_63c != 0u) {
                botw::abi::call<void>(0x0344a830u, phys,
                                      detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
            }
        } else {
            botw::GuestLocal<std::array<be<u32>, 3>> saved_pos{};
            botw::abi::call<void>(0x0344c0b8u, phys, saved_pos.ptr());
            actor = detail::ptrOf(mActor);
            botw::GuestLocal<std::array<be<u32>, 3>> offset_pos{};
            (*offset_pos)[0] = detail::readField<u32>(actor, 0x1238);
            const f32 oy = detail::readField<f32>(actor, 0x123c) - c2;
            (*offset_pos)[1] = std::bit_cast<u32>(oy);
            (*offset_pos)[2] = detail::readField<u32>(actor, 0x1240);
            botw::abi::call<void>(0x0344b8e4u, phys, offset_pos.ptr());

            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6f4) != 0u) {
                bool adjusted_mtx = false;
                bool skip_restore = false;
                if (botw::abi::call<u32>(0x0330c764u,
                                         detail::readPtr(detail::ptrOf(mActor), 0x394)) == 0u &&
                    botw::abi::call<u32>(0x03449cb8u, phys) == 0u) {
                    void* sub_83c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                    if (botw::abi::call<u32>(0x03485c18u, detail::readPtr(sub_83c, 0x18)) != 0u) {
                        void* sub_83c_b =
                            detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                        botw::abi::call<void>(0x03488a30u, detail::readPtr(sub_83c_b, 0x18),
                                              mtx_dc.ptr());
                        actor = detail::ptrOf(mActor);
                        const f32 tx = std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[3]));
                        const f32 ty = std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[7]));
                        const f32 tz = std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[11]));
                        botw::GuestLocal<std::array<be<f32>, 3>> diff{};
                        (*diff)[0] = tx - detail::readField<f32>(actor, 0x1238);
                        (*diff)[1] = ty - detail::readField<f32>(actor, 0x123c);
                        (*diff)[2] = tz - detail::readField<f32>(actor, 0x1240);
                        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
                        skip_restore = true;
                        if (dist > detail::readGlobal<f32>(0x101d34b8u)) {
                            const f32 push = detail::readGlobal<f32>(0x101d34bcu);
                            const f32 c1x =
                                std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[1])) * push;
                            const f32 c1y =
                                std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[5])) * push;
                            const f32 c1z =
                                std::bit_cast<f32>(static_cast<u32>((*mtx_dc)[9])) * push;
                            (*mtx_dc)[3] = std::bit_cast<u32>(tx - c1x);
                            (*mtx_dc)[7] = std::bit_cast<u32>(ty - c1y);
                            (*mtx_dc)[11] = std::bit_cast<u32>(tz - c1z);
                            botw::abi::call<void>(0x0344b964u, phys, mtx_dc.ptr());
                            adjusted_mtx = true;
                        }
                    }
                }
                if (!adjusted_mtx && !skip_restore) {
                    botw::abi::call<void>(0x0344b8e4u, phys, saved_pos.ptr());
                }
                botw::abi::call<void>(0x0344a830u, phys,
                                      detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
            } else {
                botw::GuestLocal<detail::LocalStorage<0x0cu>> sub_acc{};
                initActorLinkStorageLargeDmg(sub_acc.ptr());
                void* mgr = detail::readGlobalPtr(0x10463f38u);
                const void* handle_src = detail::fieldPtr(mgr, 0x40);
                if (detail::readField<s32>(handle_src, 0x4) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, sub_acc.ptr(), static_cast<void*>(nullptr));
                    botw::abi::call<void>(0x031f9d70u, sub_acc.ptr(), 2u);
                    botw::abi::call<void>(0x0344a830u, phys,
                                          detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
                } else {
                    const u32 acq = acquireActorLinkLargeDmg(sub_acc.ptr(), handle_src);
                    botw::GuestLocal<std::array<be<u32>, 3>> hit_pos{};
                    if (acq != 0u && botw::abi::call<u32>(0x0247a920u, sub_acc.ptr()) != 0u &&
                        botw::abi::call<u32>(0x0247ab2cu, sub_acc.ptr(), hit_pos.ptr()) != 0u) {
                        botw::GuestLocal<detail::LocalStorage<0xa0u>> ray{};
                        botw::GuestLocal<be<u32>> ray_init(0u);
                        botw::abi::call<void>(0x034cc1f8u, ray.ptr(), 0u, ray_init.ptr());
                        setRayMaskBitLargeDmg(ray.ptr(), 2u);
                        setRayMaskBitLargeDmg(ray.ptr(), 8u);
                        setRayMaskBitLargeDmg(ray.ptr(), 9u);
                        setRayMaskBitLargeDmg(ray.ptr(), 12u);
                        setRayMaskBitLargeDmg(ray.ptr(), 7u);
                        botw::GuestLocal<std::array<be<u32>, 3>> ray_dir{};
                        (*ray_dir)[0] = c0_bits;
                        (*ray_dir)[1] = detail::readGlobal<u32>(0x101d34c0u);
                        (*ray_dir)[2] = c0_bits;
                        botw::abi::call<void>(0x034c9e1cu, ray.ptr(), hit_pos.ptr(), ray_dir.ptr());
                        botw::abi::call<void>(0x034cc2ccu, ray.ptr(), 0u);
                        botw::GuestLocal<std::array<be<u32>, 3>> alt_pos{};
                        if (detail::readField<u8>(ray.ptr(), 0x20) != 0u &&
                            botw::abi::call<u32>(0x0247aa08u, sub_acc.ptr(), alt_pos.ptr()) != 0u) {
                            botw::abi::call<void>(0x034c9df4u, ray.ptr(), hit_pos.ptr(),
                                                  alt_pos.ptr());
                            if (botw::abi::call<u32>(0x034cc2ccu, ray.ptr(), 0u) != 0u) {
                                botw::abi::call<void>(0x034c9f68u, ray.ptr(), hit_pos.ptr());
                            } else {
                                (*hit_pos)[0] = (*alt_pos)[0];
                                (*hit_pos)[1] = (*alt_pos)[1];
                                (*hit_pos)[2] = (*alt_pos)[2];
                            }
                        }
                        botw::abi::call<void>(0x0344b8e4u, phys, hit_pos.ptr());
                        botw::abi::call<void>(0x034cc278u, ray.ptr(), 2u);
                    }
                    botw::abi::call<void>(0x031f9d70u, sub_acc.ptr(), 2u);
                    botw::abi::call<void>(0x0344a830u, phys,
                                          detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
                }
            }
        }
    }

    if (dmg_type == 8) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0xa0));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
    } else if (dmg_type == 7) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0x84));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x88));
    } else if (is_flag20 != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0x78));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
        if (is_flag7 != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0x68));
            detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
        }
    } else if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x4c, 5u) != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0x94));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
    } else if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x44) == 27u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0xac));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
    } else {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x12b8, readParamU32LargeDmg(this, 0x68));
        detail::writeField<u32>(actor, 0x12bc, readParamU32LargeDmg(this, 0x6c));
    }

    if (is_flag17 != 0u) {
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 9u, 0u, c0);
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        botw::GuestLocal<be<u32>> arg_a(0u);
        botw::GuestLocal<be<u32>> arg_b(mask & 0x20000000u);
        const u8 state =
            botw::abi::call<u8>(0x02d69d4cu, detail::ptrOf(mActor), arg_a.ptr(), arg_b.ptr());
        detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, state);
    } else if (is_flag20 != 0u) {
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 9u, 0u,
                              detail::readGlobal<f32>(0x101d34c4u));
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x90c, 1u);
        botw::GuestLocal<be<u32>> base_bits{};
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), base_bits.ptr());
        u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                (static_cast<u32>(*base_bits) + 0x80000000u) & mask);

        if (is_flag7 != 0u) {
            botw::GuestLocal<std::array<be<f32>, 3>> dir{};
            botw::abi::call<void>(0x02d6e2e4u, dir.ptr(), detail::ptrOf(mActor));
            const f32 dx = static_cast<f32>((*dir)[0]);
            const f32 dz = static_cast<f32>((*dir)[2]);
            const f32 sq = std::fmaf(dx, dx, dz * dz);
            (*dir)[1] = c0;
            if (sq > c0) {
                const f32 inv = invSqrtLargeDmg(sq, c2, detail::readGlobal<f32>(0x101d34c8u));
                (*dir)[0] = dx * inv;
                (*dir)[1] = c0 * inv;
                (*dir)[2] = dz * inv;
            }
            void* phys_cur = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            botw::GuestLocal<std::array<be<u32>, 12>> mtx_cur{};
            botw::abi::call<void>(0x0344e6a0u, phys_cur, mtx_cur.ptr());
            botw::GuestLocal<std::array<be<u32>, 3>> fwd{};
            (*fwd)[0] = (*mtx_cur)[2];
            (*fwd)[1] = (*mtx_cur)[6];
            (*fwd)[2] = (*mtx_cur)[10];
            botw::GuestLocal<std::array<be<f32>, 3>> cross{};
            botw::abi::call<void>(0x03c6fc8cu, fwd.ptr(), dir.ptr(), cross.ptr());
            mask = detail::readGlobal<u32>(0x1031c9f4u);
            if (static_cast<f32>((*cross)[1]) > c0) {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, 2u);
                botw::GuestLocal<be<u32>> cur_bits{};
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_bits.ptr());
                detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                        (static_cast<u32>(*cur_bits) + (mask & 0x40000000u)) &
                                            mask);
            } else {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, 3u);
                botw::GuestLocal<be<u32>> cur_bits{};
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_bits.ptr());
                detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                        (static_cast<u32>(*cur_bits) - (mask & 0x40000000u)) &
                                            mask);
            }
        }
    } else {
        botw::abi::call<void>(0x02d8f680u, detail::ptrOf(mActor));
    }

    bool skip_rumble = false;
    if (detail::vcallAt<u32>(dmg_info, 0x1c, 0x3c) == 6u && matchesGlobalDamageNameLargeDmg()) {
        void* cur_as = botw::abi::call<void*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        botw::GuestLocal<std::array<be<u32>, 2>> target_as{};
        (*target_as)[0] = kPlayerLargeDmgStrStateA;
        (*target_as)[1] = kPlayerLargeDmgSafeStrVtbl;
        if (safeStringEqualsLargeDmg(cur_as, target_as.ptr()) || saved_flag19 != 0u) {
            skip_rumble = true;
        }
    }

    if (!skip_rumble) {
        botw::GuestLocal<be<u32>> rumble_param(1u);
        botw::abi::call<void>(0x02daa580u, detail::readGlobalPtr(0x10463fe8u), rumble_param.ptr());
    }

    actor = detail::ptrOf(mActor);
    u32 str_addr = kPlayerLargeDmgStrStateA;
    if (((detail::readField<u32>(actor, 0x894) >> 22) & 1u) != 0u) {
        str_addr = kPlayerLargeDmgStrStateB;
    } else if (is_flag20 != 0u) {
        void* as_ctrl = detail::readPtr(actor, 0x394);
        void* slot0 = detail::readPtr(as_ctrl, 0x98);
        botw::abi::call<void>(0x0370be98u, detail::fieldPtr(slot0, 0x4), c0);
        actor = detail::ptrOf(mActor);
        as_ctrl = detail::readPtr(actor, 0x394);
        void* slot1 = detail::readPtr(as_ctrl, 0x98);
        if (detail::readField<u32>(as_ctrl, 0x94) > 1u) {
            slot1 = detail::fieldPtr(slot1, 0x34);
        }
        botw::abi::call<void>(0x0370be98u, detail::fieldPtr(slot1, 0x4), c0);
        actor = detail::ptrOf(mActor);
    }

    const f32 c1 = std::bit_cast<f32>(c1_bits);
    botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(str_addr), 0u, c1);
    actor = detail::ptrOf(mActor);
    void* expected_str = botw::abi::call<void*>(0x02d331b4u, actor, 3u);
    if (safeStringEqualsLargeDmg(detail::fieldPtr(actor, 0x91c), expected_str)) {
        void* obj_30c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x30c);
        if (obj_30c != nullptr) {
            const u32 count = botw::abi::call<u32>(0x0319893cu, obj_30c);
            if (s32ToF32ViaBiasLargeDmg(count) != c0) {
                botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, link_acc.ptr(), 2u);
}

void PlayerLargeDamage::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_2);
}

BOTW_EXPORT(0x02ca9ae0, &PlayerLargeDamage::enter_);
BOTW_EXPORT(0x02cab2b0, &PlayerLargeDamage::leave_);
BOTW_EXPORT(0x02cac5e8, &PlayerLargeDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cac728, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cac77c, &PlayerLargeDamage::isChangeable);

} // namespace uking::action
