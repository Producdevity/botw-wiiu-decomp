// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDominoRoot.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <typename T> inline T readDominoField(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(ea), sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

template <typename T> inline void writeDominoField(void* base, s32 offset, T value) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    const be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(ea), &val, sizeof(val));
#else
    (void)base;
    (void)offset;
    (void)value;
#endif
}

inline void* dominoFieldPtr(void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    return botw::guest_to_host<u8>(ea);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

inline void* readDominoPtr(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readDominoField<u32>(base, offset);
    return raw != 0u ? botw::guest_to_host<u8>(raw) : nullptr;
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

inline void* dominoGlobalPtr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return guest_addr != 0u ? botw::guest_to_host<u8>(guest_addr) : nullptr;
#else
    (void)guest_addr;
    return nullptr;
#endif
}

inline u32 readDominoGlobalU32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<u32> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<u32>(val);
#else
    (void)guest_addr;
    return 0u;
#endif
}

inline f32 readDominoGlobalF32(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<f32> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<f32>(val);
#else
    (void)guest_addr;
    return 0.0f;
#endif
}

inline void writeDominoGlobalU32(u32 guest_addr, u32 value) {
#if BOTW_GUEST_LAYOUT
    const be<u32> val(value);
    std::memcpy(botw::guest_to_host<void>(guest_addr), &val, sizeof(val));
#else
    (void)guest_addr;
    (void)value;
#endif
}

inline void* readDominoGlobalPtr(u32 guest_addr) {
    return dominoGlobalPtr(readDominoGlobalU32(guest_addr));
}

inline void copyVec3Bits(void* dst, s32 dst_off, const void* src, s32 src_off) {
    writeDominoField<u32>(dst, dst_off + 0x00, readDominoField<u32>(src, src_off + 0x00));
    writeDominoField<u32>(dst, dst_off + 0x04, readDominoField<u32>(src, src_off + 0x04));
    writeDominoField<u32>(dst, dst_off + 0x08, readDominoField<u32>(src, src_off + 0x08));
}

f32 invSqrtDomino(f32 x, f32 half, f32 three) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void writeEffectPos(u64 handle_pair, const void* pos, u32 alpha_bits) {
    void* eff_ptr = dominoGlobalPtr(static_cast<u32>(handle_pair >> 32u));
    const u32 eff_gen = static_cast<u32>(handle_pair);
    if (eff_ptr != nullptr && readDominoField<u32>(eff_ptr, 0x0c) == eff_gen) {
        copyVec3Bits(eff_ptr, 0x64, pos, 0x00);
        writeDominoField<u32>(eff_ptr, 0x70, alpha_bits);
        writeDominoField<u32>(eff_ptr, 0x74, alpha_bits);
        writeDominoField<u32>(eff_ptr, 0x138, readDominoField<u32>(eff_ptr, 0x138) | 4u);
        writeDominoField<u32>(eff_ptr, 0x78, alpha_bits);
    }
}

void scaleVec3WithOptionalNormalize(void* vec, f32 zero_f, f32 half, f32 three, f32 rate) {
    const f32 vx = readDominoField<f32>(vec, 0x00);
    const f32 vy = readDominoField<f32>(vec, 0x04);
    const f32 vz = readDominoField<f32>(vec, 0x08);
    const f32 sq_len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (sq_len > zero_f) {
        const f32 inv = invSqrtDomino(sq_len, half, three);
        writeDominoField<f32>(vec, 0x00, vx * inv);
        writeDominoField<f32>(vec, 0x04, vy * inv);
        writeDominoField<f32>(vec, 0x08, vz * inv);
    }
    writeDominoField<f32>(vec, 0x00, readDominoField<f32>(vec, 0x00) * rate);
    writeDominoField<f32>(vec, 0x04, readDominoField<f32>(vec, 0x04) * rate);
    writeDominoField<f32>(vec, 0x08, readDominoField<f32>(vec, 0x08) * rate);
}

} // namespace

bool DominoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba84u, 0x1048ba80u, 0x100e1e50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1e30u>>(type);
}

bool DominoRoot::init_(sead::Heap* heap) { return true; }

void DominoRoot::calc_() {
    void* actor = rawPtr(mActor);
    const s32 cooldown = static_cast<s32>(mCooldown);
    if (cooldown != 0) {
        mCooldown = cooldown - 1;
    }

    const u32 default_alpha_bits = readDominoGlobalU32(0x100e1ea8u);
    const f32 zero_f = readDominoGlobalF32(0x100e1e70u);
    const u32 zero_x = readDominoGlobalU32(0x10549dd0u);
    const u32 zero_y = readDominoGlobalU32(0x10549dd4u);
    const u32 zero_z = readDominoGlobalU32(0x10549dd8u);

    botw::GuestLocal<sead::Vector3f> contact_pos{};
    botw::GuestLocal<sead::Vector3f> contact_vel{};
    writeDominoField<u32>(contact_pos.ptr(), 0x00, zero_x);
    writeDominoField<u32>(contact_pos.ptr(), 0x04, zero_y);
    writeDominoField<u32>(contact_pos.ptr(), 0x08, zero_z);
    writeDominoField<u32>(contact_vel.ptr(), 0x00, zero_x);
    writeDominoField<u32>(contact_vel.ptr(), 0x04, zero_y);
    writeDominoField<u32>(contact_vel.ptr(), 0x08, zero_z);

    bool triggered = false;
    u32 fallback_flag = 0u;
    f32 impact_speed = zero_f;

    void* phys = readDominoPtr(actor, 0xf4);
    if (phys != nullptr) {
        const u32 phys_flags = readDominoField<u32>(phys, 0x50);
        if (readDominoField<u8>(rawPtr(mIsIgnoreWater_s), 0x00) != 0u) {
            writeDominoField<u32>(phys, 0x50, phys_flags | 0x00100000u);
        } else {
            writeDominoField<u32>(phys, 0x50, phys_flags & ~0x00100000u);
        }

        void* contact_mgr = readDominoPtr(phys, 0x64);
        if (contact_mgr != nullptr && readDominoPtr(contact_mgr, 0x08) != nullptr) {
            void* contact_list = readDominoPtr(contact_mgr, 0x08);
            void* contact_info = dominoFieldPtr(contact_mgr, 0x34);
            botw::GuestLocal<std::array<u8, 0x0c>> iter_check{};
            botw::abi::call<void>(0x034cefacu, iter_check.ptr(), contact_info, contact_list);
            if (readDominoField<u32>(iter_check.ptr(), 0x00) !=
                readDominoField<u32>(iter_check.ptr(), 0x08)) {
                botw::GuestLocal<std::array<u8, 0x0c>> iter_cur{};
                botw::GuestLocal<std::array<u8, 0x60>> iter_end{};
                botw::abi::call<void>(0x034cefacu, iter_cur.ptr(), contact_info, contact_list);
                botw::abi::call<void>(0x034cf0b4u, iter_end.ptr(), contact_info, contact_list, 1u);

                u32 cur_ea = readDominoField<u32>(iter_cur.ptr(), 0x00);
                const u32 end_ea = readDominoField<u32>(iter_end.ptr(), 0x00);
                while (cur_ea != end_ea) {
                    void* elem = readDominoPtr(readDominoPtr(dominoGlobalPtr(cur_ea), 0x00), 0x04);
                    if (elem != nullptr) {
                        botw::GuestLocal<sead::Vector3f> pos_out{};
                        botw::abi::call<void>(0x034cf324u, pos_out.ptr(), iter_cur.ptr(), 0u);
                        copyVec3Bits(contact_pos.ptr(), 0x00, pos_out.ptr(), 0x00);
                        copyVec3Bits(contact_vel.ptr(), 0x00, pos_out.ptr(), 0x00);

                        if (botw::abi::call<u32>(0x0348609cu, elem) == 1u) {
                            const bool is_solid = botw::abi::call<u32>(0x0348609cu, elem) == 1u ||
                                                  botw::abi::call<u32>(0x0348609cu, elem) == 2u;
                            if (is_solid) {
                                botw::GuestLocal<sead::SafeString> break_key(
                                    sead::SafeString::fromGuestAddr(0x100e1eb8u));
                                if (botw::abi::call<u32>(0x037b82e8u, this, break_key.ptr()) !=
                                        0u &&
                                    readDominoField<u8>(rawPtr(mEnableToEmitSpEffect_m), 0x00) !=
                                        0u) {
                                    botw::GuestLocal<sead::Vector3f> actor_pos{};
                                    writeDominoField<u32>(actor_pos.ptr(), 0x00,
                                                          readDominoField<u32>(actor, 0x238));
                                    writeDominoField<u32>(actor_pos.ptr(), 0x04,
                                                          readDominoField<u32>(actor, 0x248));
                                    writeDominoField<u32>(actor_pos.ptr(), 0x08,
                                                          readDominoField<u32>(actor, 0x258));
                                    botw::GuestLocal<sead::Vector3f> contact_local{};
                                    copyVec3Bits(contact_local.ptr(), 0x00, contact_pos.ptr(),
                                                 0x00);

                                    botw::GuestLocal<std::array<u8, 0x30>> inv_mtx{};
                                    botw::abi::call<void>(0x03c6fe5cu, dominoFieldPtr(actor, 0x1f8),
                                                          inv_mtx.ptr());
                                    botw::abi::call<void>(0x03c6ff74u, inv_mtx.ptr(),
                                                          inv_mtx.ptr());
                                    botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(),
                                                          contact_local.ptr(), contact_local.ptr());
                                    botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(),
                                                          actor_pos.ptr(), actor_pos.ptr());

                                    if (mEffectEmitted == 0u) {
                                        const f32 rel_y =
                                            readDominoField<f32>(contact_local.ptr(), 0x04) -
                                            readDominoField<f32>(actor_pos.ptr(), 0x04);
                                        if (!(rel_y < static_cast<f32>(mCheckHeight))) {
                                            botw::GuestLocal<std::array<u8, 0x10>> eff_handle{};
                                            void* eff_mgr = readDominoPtr(
                                                readDominoGlobalPtr(0x1046dd70u), 0x18);
                                            botw::abi::call<void>(
                                                0x0383e968u, eff_mgr,
                                                botw::global_ptr_at<u8, 0x100e1eecu>(), 2u,
                                                eff_handle.ptr());
                                            botw::abi::call<void>(0x0383f3d8u, eff_handle.ptr(),
                                                                  contact_pos.ptr());
                                            mEffectEmitted = 1u;
                                        }
                                    }
                                }
                            }
                        } else {
                            botw::GuestLocal<sead::SafeString> fall_key(
                                sead::SafeString::fromGuestAddr(0x100e1eb0u));
                            if (botw::abi::call<u32>(0x037b82e8u, this, fall_key.ptr()) != 0u) {
                                botw::abi::call<void>(0x034899ccu, elem, contact_vel.ptr(),
                                                      contact_pos.ptr());
                                impact_speed = botw::abi::call<f32>(0x03c6fcf0u, contact_vel.ptr());
                                const f32 mass_a = botw::abi::call<f32>(0x0348cc80u, phys);
                                const f32 mass_b = botw::abi::call<f32>(0x0348cd20u, elem);
                                void* owner = readDominoPtr(elem, 0x60);
                                if (readDominoGlobalU32(0x10485e9cu) == 0u) {
                                    writeDominoGlobalU32(0x10485e9cu, 1u);
                                    writeDominoGlobalU32(0x10486518u, 0x100e1e60u);
                                }
                                if (owner != nullptr &&
                                    virtualCall<u32>(owner, 0x00u, 0u,
                                                     botw::global_ptr_at<u8, 0x10486518u>()) !=
                                        0u) {
                                    botw::GuestLocal<std::array<u8, 0x0c>> link{};
                                    writeDominoField<u8>(link.ptr(), 0x00, 0u);
                                    writeDominoField<u32>(link.ptr(), 0x04, 0u);
                                    writeDominoField<u8>(link.ptr(), 0x08, 0u);
                                    botw::abi::call<void>(0x0312a6e4u, owner, link.ptr());
                                    if (readDominoField<u32>(link.ptr(), 0x04) != 0u) {
                                        const f32 impulse = (mass_a * mass_b) * impact_speed;
                                        const f32 threshold =
                                            readDominoField<f32>(rawPtr(mPointVelTh_s), 0x00);
                                        if (!(impulse < threshold)) {
                                            if (static_cast<s32>(mCooldown) == 0) {
                                                botw::abi::call<void>(0x0359c048u, actor, 4u);
                                                botw::GuestLocal<std::array<u8, 0x08>> fx_handle{};
                                                writeDominoField<u32>(fx_handle.ptr(), 0x00, 0u);
                                                writeDominoField<u32>(fx_handle.ptr(), 0x04, 0u);
                                                botw::abi::call<void>(
                                                    0x0359bb54u, actor,
                                                    botw::global_ptr_at<u8, 0x100e1ed4u>(),
                                                    fx_handle.ptr());
                                                void* fx_node =
                                                    readDominoPtr(fx_handle.ptr(), 0x00);
                                                const u32 fx_gen =
                                                    readDominoField<u32>(fx_handle.ptr(), 0x04);
                                                if (fx_node != nullptr &&
                                                    readDominoField<u32>(fx_node, 0x0c) != fx_gen &&
                                                    readDominoField<u32>(fx_node, 0x0c) == fx_gen) {
                                                    copyVec3Bits(fx_node, 0x7c, contact_pos.ptr(),
                                                                 0x00);
                                                    writeDominoField<u16>(
                                                        fx_node, 0x54,
                                                        static_cast<u16>(
                                                            readDominoField<u16>(fx_node, 0x54) |
                                                            0x100u));
                                                    writeDominoField<u16>(
                                                        fx_node, 0x56,
                                                        static_cast<u16>(
                                                            readDominoField<u16>(fx_node, 0x56) |
                                                            0x100u));
                                                }
                                                void* eff_mgr = readDominoPtr(
                                                    readDominoGlobalPtr(0x1046dd70u), 0x18);
                                                const u64 fx_pair = botw::abi::call<u64>(
                                                    0x031abb78u, eff_mgr,
                                                    botw::global_ptr_at<u8, 0x100e1ee0u>());
                                                writeEffectPos(fx_pair, contact_pos.ptr(),
                                                               default_alpha_bits);
                                                mCooldown = 10;
                                            }
                                            triggered = true;
                                        }
                                    }
                                    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
                                }
                            }
                        }
                    }

                    const u32 inner_end = readDominoField<u32>(iter_cur.ptr(), 0x08);
                    do {
                        cur_ea += 4u;
                        writeDominoField<u32>(iter_cur.ptr(), 0x00, cur_ea);
                        if (cur_ea == inner_end) {
                            break;
                        }
                    } while (
                        (readDominoField<u8>(readDominoPtr(dominoGlobalPtr(cur_ea), 0x00), 0x44) &
                         1u) != 0u);
                }
            }
        }
    }

    botw::GuestLocal<sead::SafeString> fall_key_fb(sead::SafeString::fromGuestAddr(0x100e1eb0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, fall_key_fb.ptr()) != 0u && !triggered) {
        if (botw::abi::call<u32>(0x02c19788u, actor) != 0u) {
            const s32 hit_count = botw::abi::call<s32>(0x02c197d4u, actor);
            for (s32 i = 0; i < hit_count; ++i) {
                void* hit = botw::abi::call<void*>(0x02c1974cu, actor, i);
                if (hit != nullptr) {
                    copyVec3Bits(contact_pos.ptr(), 0x00, hit, 0x00);
                    fallback_flag = botw::abi::call<u32>(0x02c17e84u, hit, 0x1010u);
                    impact_speed = botw::abi::call<f32>(0x03c6fcf0u, dominoFieldPtr(hit, 0x84));
                    copyVec3Bits(contact_vel.ptr(), 0x00, hit, 0x84);
                }
            }
        }
    }

    botw::GuestLocal<sead::SafeString> fall_key_end(sead::SafeString::fromGuestAddr(0x100e1eb0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, fall_key_end.ptr()) != 0u &&
        (triggered || fallback_flag != 0u) && phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> forward{};
        writeDominoField<f32>(forward.ptr(), 0x00,
                              readDominoField<f32>(actor, 0x200) * impact_speed);
        writeDominoField<f32>(forward.ptr(), 0x04, zero_f * impact_speed);
        writeDominoField<f32>(forward.ptr(), 0x08,
                              readDominoField<f32>(actor, 0x220) * impact_speed);

        botw::GuestLocal<sead::Vector3f> world_up{};
        copyVec3Bits(world_up.ptr(), 0x00, botw::global_ptr_at<u8, 0x10549de8u>(), 0x00);
        botw::GuestLocal<sead::Vector3f> rot_axis{};
        botw::abi::call<void>(0x03c6fc8cu, world_up.ptr(), forward.ptr(), rot_axis.ptr());

        const f32 half = readDominoGlobalF32(0x100e1e84u);
        const f32 three = readDominoGlobalF32(0x100e1eacu);
        scaleVec3WithOptionalNormalize(forward.ptr(), zero_f, half, three,
                                       readDominoField<f32>(rawPtr(mLinearRate_s), 0x00));
        scaleVec3WithOptionalNormalize(rot_axis.ptr(), zero_f, half, three,
                                       readDominoField<f32>(rawPtr(mAngRate_s), 0x00));

        botw::GuestLocal<sead::Vector3f> inertia{};
        botw::abi::call<void>(0x0348cdb0u, phys, inertia.ptr());
        writeDominoField<f32>(rot_axis.ptr(), 0x00,
                              readDominoField<f32>(rot_axis.ptr(), 0x00) /
                                  readDominoField<f32>(inertia.ptr(), 0x00));
        writeDominoField<f32>(rot_axis.ptr(), 0x04,
                              readDominoField<f32>(rot_axis.ptr(), 0x04) /
                                  readDominoField<f32>(inertia.ptr(), 0x04));
        writeDominoField<f32>(rot_axis.ptr(), 0x08,
                              readDominoField<f32>(rot_axis.ptr(), 0x08) /
                                  readDominoField<f32>(inertia.ptr(), 0x08));

        botw::abi::call<void>(0x0256a654u, this, forward.ptr(), rot_axis.ptr());
        botw::abi::call<void>(0x0359baa8u, actor, botw::global_ptr_at<u8, 0x100e1ec4u>(), 0u);

        void* eff_mgr = readDominoPtr(readDominoGlobalPtr(0x1046dd70u), 0x18);
        const u64 fx_pair =
            botw::abi::call<u64>(0x031abb78u, eff_mgr, botw::global_ptr_at<u8, 0x100e1efcu>());

        botw::GuestLocal<std::array<be<f32>, 6>> aabb{};
        const u32 min_init = readDominoGlobalU32(0x100e1e7cu);
        const u32 max_init = readDominoGlobalU32(0x100e1e80u);
        writeDominoField<u32>(aabb.ptr(), 0x00, min_init);
        writeDominoField<u32>(aabb.ptr(), 0x04, min_init);
        writeDominoField<u32>(aabb.ptr(), 0x08, min_init);
        writeDominoField<u32>(aabb.ptr(), 0x0c, max_init);
        writeDominoField<u32>(aabb.ptr(), 0x10, max_init);
        writeDominoField<u32>(aabb.ptr(), 0x14, max_init);
        botw::abi::call<void>(0x0348c7d0u, phys, aabb.ptr());

        const f32 min_y = readDominoField<f32>(aabb.ptr(), 0x04);
        const f32 max_y = readDominoField<f32>(aabb.ptr(), 0x10);
        const f32 center_y = -std::fmaf(max_y - min_y, half, -((min_y + max_y) * half));
        botw::GuestLocal<sead::Vector3f> eff_pos{};
        writeDominoField<u32>(eff_pos.ptr(), 0x00, readDominoField<u32>(contact_pos.ptr(), 0x00));
        writeDominoField<f32>(eff_pos.ptr(), 0x04, center_y);
        writeDominoField<u32>(eff_pos.ptr(), 0x08, readDominoField<u32>(contact_pos.ptr(), 0x08));
        writeEffectPos(fx_pair, eff_pos.ptr(), default_alpha_bits);
    }
}

void DominoRoot::leave_() {}

void DominoRoot::loadParams_() {
    getStaticParam(&mPointVelTh_s, "PointVelTh");
    getStaticParam(&mLinearRate_s, "LinearRate");
    getStaticParam(&mAngRate_s, "AngRate");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreWater_s, "IsIgnoreWater");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

BOTW_EXPORT(0x0256b5e4, &DominoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0256a520, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0256a574, &DominoRoot::init_);
BOTW_EXPORT(0x0256a740, &DominoRoot::calc_);
BOTW_EXPORT(0x0256b0c4, &DominoRoot::leave_);
BOTW_EXPORT(0x0256b0c8, &DominoRoot::loadParams_);

} // namespace uking::ai
