// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRoot.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

constexpr u32 kOSMemoryBarrierAddr = 0x04005140u;

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}
#endif

f32 calcInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

bool isCurrentChildAddr(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, name.ptr()) != 0u;
}

bool isChildDone(const void* child) {
    return virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u;
}

void notifyActorEvent(void* actor) {
    botw::GuestLocal<sead::SafeString> event_name(sead::SafeString::fromGuestAddr(0x100f1520u));
    botw::abi::call<void>(0x0339bd38u, actor, event_name.ptr());
}

} // namespace

EnemyRoot* EnemyRoot::construct(EnemyRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnemyRoot*>(kOperatorNew, 0x130u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f16f0u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    for (u32 off = 0x24u; off <= 0x34u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    initSafeString(self, 0x38u);

    fieldAt<be<u32>>(self, 0x40u) = 0u;
    for (u32 off = 0x44u; off <= 0x64u; off += 8u)
        initSafeString(self, off);

    fieldAt<be<u32>>(self, 0x6cu) = 0u;
    fieldAt<be<u32>>(self, 0x70u) = 0u;
    fieldAt<be<u32>>(self, 0x74u) = 0u;

    fieldAt<be<u32>>(self, 0x98u) = 0x100f1434u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x78u);
    fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;
    fieldAt<u8>(self, 0x94u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x01800004u;
    fieldAt<u8>(self, 0xa0u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x101ad3d8u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));

    fieldAt<be<u32>>(self, 0xa4u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xa8u) = 0x08000017u;
    fieldAt<u8>(self, 0xacu) = 0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x100f146cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb4u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc0u);
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        fieldAt<be<u32>>(self, 0xccu + i * 4u) = ident[i];
    fieldAt<be<u32>>(self, 0xfcu) = 0u;

    fieldAt<be<u32>>(self, 0x100u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x104u) = 0x080000b3u;
    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<be<u32>>(self, 0x10cu) = 0x100f14b4u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x110u);
    fieldAt<be<u32>>(self, 0x11cu) = 1u;
    botw::abi::call<void>(0x0378dce8u, reinterpret_cast<u8*>(self) + 0x110u, actor_raw, 0u);
    botw::abi::call<void>(0x04005140u);
    fieldAt<be<u32>>(self, 0x11cu) = 0u;

    fieldAt<u8>(self, 0x120u) = 0u;
    botw::abi::call<void>(0x02b25b1cu, reinterpret_cast<u8*>(self) + 0x124u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void EnemyRoot::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutOfWaterOffset_s, "OutOfWaterOffset");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSmallSpreadDist_s, "SmallSpreadDist");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getStaticParam(&mIgnoreHell_s, "IgnoreHell");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
    getAITreeVariable(&mCreateDeadConditionType_a, "CreateDeadConditionType");
    getAITreeVariable(&mForceSealSilentKillCount_a, "ForceSealSilentKillCount");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

void EnemyRoot::leave_() {}

void EnemyRoot::calc_() {
    botw::abi::call<void>(0x025e75c4u, this);
    botw::abi::call<void>(0x02b25c58u, reinterpret_cast<u8*>(this) + 0x124u, rawPtr(mActor));

    if (isCurrentChildAddr(this, 0x100f1510u)) {
        void* const child = virtualCall<void*>(this, 0x0cu, 25u);
        if (isChildDone(child)) {
            fieldAt<u8>(this, 0x120u) = 0u;
            virtualCall<void>(this, 0x0cu, 37u);
            return;
        }
    } else if (fieldAt<u8>(this, 0x120u) != 0u) {
        virtualCall<void>(this, 0x0cu, 41u);
        return;
    }

    if (void* const state_obj = rawPtr(fieldAt<gptr<void>>(this, 0x20u))) {
        const bool is_special_child = isCurrentChildAddr(this, 0x100f1518u);
        const u8 state_flags = fieldAt<u8>(state_obj, 0x0cu);
        fieldAt<u8>(state_obj, 0x0cu) = is_special_child ? static_cast<u8>(state_flags | 0x04u)
                                                         : static_cast<u8>(state_flags & 0xfbu);
        botw::abi::call<void>(0x02b292c0u, rawPtr(fieldAt<gptr<void>>(this, 0x20u)));
    }

    void* const actor = rawPtr(mActor);
    virtualCall<void>(this, 0x0cu, 42u);

    void* const sensor = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
    if (sensor != nullptr &&
        ((static_cast<u32>(fieldAt<be<u16>>(sensor, 0x18eu)) >> 1u) & 1u) != 0u) {
        const f32 zero_threshold = static_cast<f32>(botw::global_at<be<f32>, 0x100f14e0u>());
        f32 spread_dist = 0.0f;
        bool should_spread = false;

        if (virtualCall<u32>(sensor, 0x1cu, 8u, 10u) != 0u) {
            if (static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) == 0u) {
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100f14a4u;
            }
            void* const checked_actor = rawPtr(mActor);
            bool skip_spread = false;
            if (checked_actor != nullptr &&
                virtualCall<u32>(checked_actor, 0xe8u, 0u,
                                 botw::global_ptr_at<u8, 0x104867b8u>()) != 0u &&
                ((static_cast<u32>(fieldAt<be<u32>>(checked_actor, 0xa0cu)) >> 8u) & 1u) != 0u) {
                const auto* const counter = virtualCall<const be<s32>*>(actor, 0xe8u, 86u);
                if (counter != nullptr && static_cast<s32>(*counter) <= 0) {
                    skip_spread = true;
                }
            }
            if (!skip_spread) {
                spread_dist = static_cast<f32>(*rawPtr(mSmallSpreadDist_s));
                should_spread = spread_dist > zero_threshold;
            }
        } else if (virtualCall<u32>(sensor, 0x1cu, 8u, 0u) != 0u) {
            spread_dist = static_cast<f32>(*rawPtr(mSmallSpreadDist_s));
            should_spread = spread_dist > zero_threshold;
        } else {
            spread_dist = static_cast<f32>(*rawPtr(mSpreadDist_s));
            should_spread = spread_dist > zero_threshold;
        }

        if (should_spread) {
            const f32 spread_dist_sq = spread_dist * spread_dist;
            botw::GuestLocal<std::array<be<u32>, 12>> mtx_buf;
            virtualCall<void>(sensor, 0x1cu, 34u, mtx_buf.ptr());
            void* const probe_handle = virtualCall<void*>(sensor, 0x1cu, 35u);
            if (botw::abi::call<u32>(0x0378da88u, probe_handle) != 0u) {
                void* const src_actor = rawPtr(mActor);
                void* const target_handle = virtualCall<void*>(sensor, 0x1cu, 35u);
                void* const lock_addr = reinterpret_cast<u8*>(this) + 0xfcu;
                acquireGuestSpinLock(lock_addr);
                botw::abi::call<void>(0x0378dce8u, reinterpret_cast<u8*>(this) + 0xb4u, src_actor,
                                      0u);
                botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0xc0u,
                                      target_handle);
                botw::abi::call<void>(0x03c6fe5cu, mtx_buf.ptr(),
                                      reinterpret_cast<u8*>(this) + 0xccu);
                botw::abi::call<void>(kOSMemoryBarrierAddr);
                releaseGuestSpinLock(lock_addr);

                void* const list_owner = rawPtr(mActor);
                if (void* const list_obj = rawPtr(fieldAt<gptr<void>>(list_owner, 0x38cu))) {
                    botw::GuestLocal<sead::Vector3f> self_pos;
                    fieldAt<be<u32>>(self_pos.ptr(), 0x0u) = fieldAt<be<u32>>(list_owner, 0x204u);
                    fieldAt<be<u32>>(self_pos.ptr(), 0x4u) = fieldAt<be<u32>>(list_owner, 0x214u);
                    fieldAt<be<u32>>(self_pos.ptr(), 0x8u) = fieldAt<be<u32>>(list_owner, 0x224u);

                    botw::GuestLocal<std::array<be<u32>, 5>> iter_state;
                    fieldAt<be<u32>>(iter_state.ptr(), 0x00u) = 0xffffffffu;
                    fieldAt<be<u32>>(iter_state.ptr(), 0x04u) = 0u;
                    fieldAt<be<u32>>(iter_state.ptr(), 0x08u) = 0u;
                    fieldAt<be<u32>>(iter_state.ptr(), 0x0cu) = 0u;
                    fieldAt<be<u32>>(iter_state.ptr(), 0x10u) = 0x101b1198u;

                    void* const iter_list = static_cast<u8*>(list_obj) + 4u;
                    for (void* entry =
                             botw::abi::call<void*>(0x03180344u, iter_list, iter_state.ptr());
                         entry != nullptr;
                         entry = botw::abi::call<void*>(0x03180344u, iter_list, iter_state.ptr())) {
                        botw::GuestLocal<sead::Vector3f> entry_pos;
                        fieldAt<be<u32>>(entry_pos.ptr(), 0x0u) = fieldAt<be<u32>>(entry, 0x58u);
                        fieldAt<be<u32>>(entry_pos.ptr(), 0x4u) = fieldAt<be<u32>>(entry, 0x68u);
                        fieldAt<be<u32>>(entry_pos.ptr(), 0x8u) = fieldAt<be<u32>>(entry, 0x78u);
                        const f32 entry_dist_sq =
                            botw::abi::call<f32>(0x03c6fcc8u, entry_pos.ptr(), self_pos.ptr());
                        if (entry_dist_sq < spread_dist_sq) {
                            botw::GuestLocal<std::array<u8, 12>> handle_buf;
                            fieldAt<u8>(handle_buf.ptr(), 0x0u) = 0u;
                            fieldAt<be<u32>>(handle_buf.ptr(), 0x4u) = 0u;
                            fieldAt<u8>(handle_buf.ptr(), 0x8u) = 0u;

                            const s32 entry_idx = static_cast<s32>(fieldAt<be<s32>>(entry, 0x8u));
                            if (entry_idx == -1) {
                                botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(), nullptr);
                            } else {
                                void* const entry_lock = botw::abi::call<void*>(
                                    0x0378d87cu, rawPtr(fieldAt<gptr<void>>(entry, 0x4u)));
                                void* found_actor = botw::abi::call<void*>(
                                    0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(entry, 0x4u)),
                                    static_cast<s32>(fieldAt<be<s32>>(entry, 0x8u)),
                                    static_cast<u32>(fieldAt<u8>(entry, 0xcu)));
                                if (found_actor != nullptr) {
                                    if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) ==
                                        0u) {
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1424u;
                                    }
                                    if (virtualCall<u32>(found_actor, 0xe8u, 0u,
                                                         botw::global_ptr_at<u8, 0x10485cdcu>()) ==
                                        0u) {
                                        found_actor = nullptr;
                                    }
                                    botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(),
                                                          found_actor);
                                }
                                if (entry_lock != nullptr) {
                                    botw::abi::call<void>(0x030bb69cu, entry_lock);
                                }
                            }
                            void* const link_val =
                                botw::abi::call<void*>(0x030e0414u, handle_buf.ptr());
                            botw::abi::call<void>(0x02b38984u, reinterpret_cast<u8*>(this) + 0xa4u,
                                                  link_val, 1u);
                            botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
                        }
                    }
                    botw::abi::call<void>(0x03180688u, iter_state.ptr(), 0u);
                }

                botw::GuestLocal<sead::Vector3f> target_pos;
                botw::abi::call<void>(0x0379864cu, rawPtr(mActor), target_pos.ptr());
                void* const post_actor = rawPtr(mActor);
                const f32 dz = static_cast<f32>(fieldAt<be<f32>>(target_pos.ptr(), 0x8u)) -
                               static_cast<f32>(fieldAt<be<f32>>(post_actor, 0x224u));
                const f32 dx = static_cast<f32>(fieldAt<be<f32>>(target_pos.ptr(), 0x0u)) -
                               static_cast<f32>(fieldAt<be<f32>>(post_actor, 0x204u));
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                f32 inv_dist = zero_threshold;
                if (dist_sq > zero_threshold) {
                    inv_dist = calcInvSqrt(
                        dist_sq, static_cast<f32>(botw::global_at<be<f32>, 0x100f1508u>()),
                        static_cast<f32>(botw::global_at<be<f32>, 0x100f150cu>()));
                }
                if (inv_dist * dist_sq < spread_dist) {
                    virtualCallThis<void>(this, 0x3cu, 2u, reinterpret_cast<u8*>(this) + 0x38u);
                    botw::abi::call<void>(0x02959104u, rawPtr(mActor),
                                          reinterpret_cast<u8*>(this) + 0xa4u,
                                          rawPtr(fieldAt<gptr<void>>(this, 0x38u)));
                }
            }
        }
    }

    void* const cur_child = virtualCall<void*>(this, 0x0cu, 25u);
    const bool child_done = isChildDone(cur_child);
    if (virtualCall<u32>(this, 0x0cu, 35u) != 0u && !child_done) {
        if (isChildDone(cur_child)) {
            virtualCall<void>(this, 0x0cu, 37u);
        }
        return;
    }

    const bool alt_mode = virtualCall<u32>(this, 0x0cu, 40u) != 0u;
    const bool can_change = child_done || virtualCall<u32>(this, 0x0cu, 5u) != 0u;
    if (virtualCall<u32>(this, 0x0cu, 34u) != 0u) {
        virtualCall<void>(this, 0x0cu, 36u);
        return;
    }

    if (isCurrentChildAddr(this, 0x100f1518u)) {
        notifyActorEvent(rawPtr(mActor));
        if (isChildDone(cur_child)) {
            virtualCall<void>(this, 0x0cu, 37u);
        }
        return;
    }

    if (can_change) {
        if (!alt_mode) {
            if (botw::abi::call<u32>(0x025e76b8u, this) != 0u) {
                virtualCall<void>(this, 0x0cu, 38u);
                return;
            }
        } else if (botw::abi::call<u32>(0x025e7650u, this) != 0u) {
            void* const state_obj = rawPtr(fieldAt<gptr<void>>(this, 0x20u));
            if (state_obj == nullptr ||
                ((static_cast<u32>(fieldAt<u8>(state_obj, 0x0cu)) >> 1u) & 1u) == 0u) {
                virtualCall<void>(this, 0x0cu, 37u);
                return;
            }
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x100f1528u>(), nullptr);
            return;
        }
    }

    if (isCurrentChildAddr(this, 0x100f1530u)) {
        void* const state_obj = rawPtr(fieldAt<gptr<void>>(this, 0x20u));
        if (state_obj != nullptr &&
            ((static_cast<u32>(fieldAt<u8>(state_obj, 0x0cu)) >> 1u) & 1u) != 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x100f1528u>(), nullptr);
            return;
        }
    }

    void* const handle_slot = virtualCall<void*>(actor, 0xe8u, 129u);
    if (handle_slot != nullptr &&
        (static_cast<u32>(fieldAt<be<u16>>(handle_slot, 0x18u)) & 1u) != 0u) {
        notifyActorEvent(rawPtr(mActor));
        if (!isCurrentChildAddr(this, 0x100f1538u) &&
            (virtualCall<u32>(cur_child, 0x0cu, 5u) != 0u || isChildDone(cur_child))) {
            botw::abi::call<void>(0x025e7714u, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x025e7848u, this, 1u) != 0u) {
        return;
    }

    if (isChildDone(cur_child)) {
        virtualCall<void>(this, 0x0cu, 37u);
    }
}

bool EnemyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100f1414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f13f4u>>(type);
}

BOTW_EXPORT(0x025e6eb4, &EnemyRoot::construct);
BOTW_EXPORT(0x025e7950, &EnemyRoot::calc_);
BOTW_EXPORT(0x025e83dc, &EnemyRoot::loadParams_);

BOTW_EXPORT(0x025e83d8, &EnemyRoot::leave_);
BOTW_EXPORT(0x025e9354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025e93a8, &EnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
