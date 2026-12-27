// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Ecosystem/ecoLevelSensor.h"

#include "KingSystem/Utils/Byaml/Byaml.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include <array>
#include <cmath>
#include <cstring>

namespace ksys::eco {

namespace {

constexpr u32 kLoadRequestCtorAddr = 0x037e5bfcu;
constexpr u32 kLoadRequestDtorAddr = 0x037e5be8u;
constexpr u32 kHandleLoadAddr = 0x037e6210u;
constexpr u32 kHandleGetResourceAddr = 0x037e61a8u;
constexpr u32 kSafeStringCopyAddr = 0x030b0cb8u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kByamlIterCtorAddr = 0x0396bdd8u;

#if BOTW_GUEST_LAYOUT
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kRequesterStrAddr = 0x102a4658u;
constexpr u32 kLevelSensorPathAddr = 0x102a4664u;
constexpr u32 kDirectResTypeInfoGuardAddr = 0x10485eecu;
constexpr u32 kDirectResTypeInfoSlotAddr = 0x104868ecu;
constexpr u32 kDirectResTypeInfoValAddr = 0x102a4640u;
#endif

struct LoadRequestStorage {
    u8 mData[0x50];
};

struct DirectResource {
    gptr<const void> mVtable;
    gptr<const void> mRawData;
};

} // namespace

void LevelSensor::init(void* heap) {
    botw::GuestLocal<LoadRequestStorage> req;
    botw::abi::call<void>(kLoadRequestCtorAddr, req.ptr());

    botw::GuestLocal<sead::SafeString> requester;
    botw::GuestLocal<sead::SafeString> path;
#if BOTW_GUEST_LAYOUT
    requester->mStringTop = botw::guest_to_host<const char>(kRequesterStrAddr);
    requester->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::abi::call<void>(kSafeStringCopyAddr, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          requester.ptr());

    path->mStringTop = botw::guest_to_host<const char>(kLevelSensorPathAddr);
    path->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
#else
    botw::abi::call<void>(kSafeStringCopyAddr, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          requester.ptr());
#endif
    botw::abi::call<void>(kHandleLoadAddr, mResHandle, path.ptr(), req.ptr(), 0);
    auto* res = botw::abi::call<DirectResource*>(kHandleGetResourceAddr, mResHandle);

#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(kDirectResTypeInfoGuardAddr);
    auto* type_slot = botw::guest_to_host<be<u32>>(kDirectResTypeInfoSlotAddr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *type_slot = kDirectResTypeInfoValAddr;
    }
    if (res != nullptr) {
        const u32 check_fn = *botw::guest_to_host<const be<u32>>(res->mVtable.raw() + 0x0cu);
        if (botw::abi::call<s32>(check_fn, res, type_slot) == 0)
            res = nullptr;
    }
#endif

    void* iter = botw::abi::call<void*>(kOperatorNewHeapAddr, 8u, heap, 4);
    if (iter != nullptr)
        iter = botw::abi::call<void*>(kByamlIterCtorAddr, iter,
                                      static_cast<const void*>(res->mRawData));
    mRootIter = iter;
    botw::abi::call<void>(kLoadRequestDtorAddr, req.ptr(), 0);
}

bool LevelSensor::scaleWeapon(const sead::SafeString* weapon_name, s32 modifier,
                              gptr<const char>* out_name, be<s32>* out_modifier,
                              const void* actor) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kCanScaleAtPos = 0x032afd88u;
    constexpr u32 kByamlIterDefaultCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
    constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
    constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;

    if (actor != nullptr) {
        const auto* raw_actor = static_cast<const u8*>(actor);
        const auto sub = *reinterpret_cast<const gptr<const u8>*>(raw_actor + 0x4fcu);
        botw::GuestLocal<std::array<be<u32>, 3>> pos;
        if (sub != nullptr) {
            std::memcpy((*pos).data(), sub.get() + 0x38u, 12);
        } else {
            std::memcpy(&(*pos)[0], raw_actor + 0x204u, 4);
            std::memcpy(&(*pos)[1], raw_actor + 0x214u, 4);
            std::memcpy(&(*pos)[2], raw_actor + 0x224u, 4);
        }
        if (botw::abi::call<u32>(kCanScaleAtPos, this, pos.ptr()) == 0u)
            return false;
    }

    botw::GuestLocal<al::ByamlIter> series_iter;
    botw::abi::call<void>(kByamlIterDefaultCtor, series_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), series_iter.ptr(),
                             botw::guest_to_host<const char>(0x102a4688u)) == 0u) {
        return false;
    }

    const s32 series_size = series_iter->getSize();
    for (s32 i = 0; i < series_size; ++i) {
        botw::GuestLocal<al::ByamlIter> group_iter;
        botw::abi::call<void>(kByamlIterDefaultCtor, group_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByIndex, series_iter.ptr(), group_iter.ptr(), i) ==
            0u) {
            return false;
        }

        botw::GuestLocal<al::ByamlIter> items_iter;
        botw::abi::call<void>(kByamlIterDefaultCtor, items_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByKey, group_iter.ptr(), items_iter.ptr(),
                                 botw::guest_to_host<const char>(0x102a4690u)) == 0u) {
            return false;
        }

        for (s32 j = 0; j < items_iter->getSize() - 1; ++j) {
            botw::GuestLocal<al::ByamlIter> item_iter;
            botw::abi::call<void>(kByamlIterDefaultCtor, item_iter.ptr());
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, items_iter.ptr(), item_iter.ptr(),
                                     j) == 0u) {
                return false;
            }

            botw::GuestLocal<gptr<const char>> item_name;
            if (!item_iter->tryGetStringByKey(reinterpret_cast<const char**>(item_name.ptr()),
                                              botw::guest_to_host<const char>(0x102a4698u))) {
                return false;
            }

            botw::GuestLocal<be<f32>> point;
            if (botw::abi::call<u32>(kByamlTryGetFloatByKey, item_iter.ptr(), point.ptr(),
                                     botw::guest_to_host<const char>(0x102a4680u)) == 0u) {
                return false;
            }

            botw::GuestLocal<be<s32>> plus;
            if (botw::abi::call<u32>(kByamlTryGetIntByKey, item_iter.ptr(), plus.ptr(),
                                     botw::guest_to_host<const char>(0x102a46a0u)) == 0u) {
                return false;
            }

            bool rank_match = false;
            const s32 plus_val = static_cast<s32>(*plus);
            if (modifier == 0)
                rank_match = (plus_val == -1);
            else if (modifier == 2)
                rank_match = (plus_val == 0);
            else if (modifier == 3)
                rank_match = (plus_val == 1);

            if (!rank_match || !(static_cast<f32>(*point) < static_cast<f32>(mEnemyPoints)))
                continue;

            botw::GuestLocal<sead::SafeString> candidate(item_name->get());
            if (!weapon_name->isEqual(*candidate))
                continue;

            botw::GuestLocal<u8> not_rank_up(0u);
            if (botw::abi::call<u32>(kByamlTryGetBoolByKey, group_iter.ptr(), not_rank_up.ptr(),
                                     botw::guest_to_host<const char>(0x102a46b0u)) == 0u) {
                return false;
            }

            botw::GuestLocal<al::ByamlIter> next_iter;
            botw::abi::call<void>(kByamlIterDefaultCtor, next_iter.ptr());
            s32 k = j + 1;
            s32 best_idx = -1;
            botw::GuestLocal<be<f32>> next_point;
            *next_point = *botw::guest_to_host<const be<f32>>(0x102a4650u);

            while (k < items_iter->getSize()) {
                if (botw::abi::call<u32>(kByamlTryGetIterByIndex, items_iter.ptr(), next_iter.ptr(),
                                         k) == 0u) {
                    return false;
                }
                if (botw::abi::call<u32>(kByamlTryGetFloatByKey, next_iter.ptr(), next_point.ptr(),
                                         botw::guest_to_host<const char>(0x102a4680u)) == 0u) {
                    return false;
                }
                if (*not_rank_up != 0u) {
                    botw::GuestLocal<gptr<const char>> next_name;
                    if (!next_iter->tryGetStringByKey(
                            reinterpret_cast<const char**>(next_name.ptr()),
                            botw::guest_to_host<const char>(0x102a4698u))) {
                        return false;
                    }
                    botw::GuestLocal<sead::SafeString> next_ss(next_name->get());
                    if (!weapon_name->isEqual(*next_ss)) {
                        ++k;
                        continue;
                    }
                }
                best_idx = k;
                if (!(static_cast<f32>(mEnemyPoints) > static_cast<f32>(*next_point)))
                    break;
                ++k;
            }

            if (best_idx < 0)
                return false;
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, items_iter.ptr(), next_iter.ptr(),
                                     best_idx) == 0u) {
                return false;
            }

            botw::GuestLocal<gptr<const char>> out_str;
            if (!next_iter->tryGetStringByKey(reinterpret_cast<const char**>(out_str.ptr()),
                                              botw::guest_to_host<const char>(0x102a4698u))) {
                return false;
            }
            botw::GuestLocal<gptr<const char>> unused1;
            if (!group_iter->tryGetStringByKey(reinterpret_cast<const char**>(unused1.ptr()),
                                               botw::guest_to_host<const char>(0x102a46a8u))) {
                return false;
            }
            botw::GuestLocal<gptr<const char>> unused2;
            if (!group_iter->tryGetStringByKey(reinterpret_cast<const char**>(unused2.ptr()),
                                               botw::guest_to_host<const char>(0x102a46bcu))) {
                return false;
            }

            botw::GuestLocal<be<s32>> out_plus;
            if (botw::abi::call<u32>(kByamlTryGetIntByKey, next_iter.ptr(), out_plus.ptr(),
                                     botw::guest_to_host<const char>(0x102a46a0u)) == 0u) {
                return false;
            }

            *out_name = *out_str;
            const s32 out_plus_val = static_cast<s32>(*out_plus);
            if (out_plus_val == 0)
                *out_modifier = 2;
            else if (out_plus_val == 1)
                *out_modifier = 3;
            else
                *out_modifier = 0;
            return true;
        }
    }
    return false;
#else
    (void)weapon_name;
    (void)modifier;
    (void)out_name;
    (void)out_modifier;
    (void)actor;
    return false;
#endif
}

bool LevelSensor::scaleActor(const sead::SafeString* name, const void* actor_data,
                             gptr<const char>* out_name, void* param_pack, const void* pos) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kCanScaleAtPos = 0x032afd88u;
    constexpr u32 kParseParamS32 = 0x03420b1cu;
    constexpr u32 kByamlIterDefaultCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kGetActorName = 0x031378ecu;
    constexpr u32 kMapWeaponRank = 0x033b0eecu;
    constexpr u32 kParamPackSetParam = 0x031f9870u;

    if (botw::abi::call<u32>(kCanScaleAtPos, this, pos) == 0u)
        return false;

    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    auto starts_with_rodata = [nul](const char* str, u32 prefix_addr) -> bool {
        const char* prefix = botw::guest_to_host<const char>(prefix_addr);
        for (s32 i = 0;; ++i) {
            if (static_cast<u8>(prefix[i]) == nul)
                return true;
            if (str[i] != prefix[i])
                return false;
        }
    };

    const auto* actor_bytes = static_cast<const u8*>(actor_data);
    if (starts_with_rodata(name->cstr(), 0x102a46d0u)) {
        botw::GuestLocal<be<s32>> mode(0);
        botw::GuestLocal<sead::SafeString> mode_key(botw::guest_to_host<const char>(0x102a4700u));
        const u32 got_mode =
            botw::abi::call<u32>(kParseParamS32, actor_bytes + 0x1cu, mode.ptr(), mode_key.ptr());
        if (got_mode != 0u && static_cast<s32>(*mode) > 0) {
            botw::GuestLocal<al::ByamlIter> series_iter;
            botw::abi::call<void>(kByamlIterDefaultCtor, series_iter.ptr());
            if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), series_iter.ptr(),
                                     botw::guest_to_host<const char>(0x102a46d8u)) == 0u) {
                return false;
            }

            const s32 series_size = series_iter->getSize();
            for (s32 i = 0; i < series_size; ++i) {
                botw::GuestLocal<al::ByamlIter> group_iter;
                botw::abi::call<void>(kByamlIterDefaultCtor, group_iter.ptr());
                if (botw::abi::call<u32>(kByamlTryGetIterByIndex, series_iter.ptr(),
                                         group_iter.ptr(), i) == 0u) {
                    return false;
                }

                botw::GuestLocal<al::ByamlIter> actors_iter;
                botw::abi::call<void>(kByamlIterDefaultCtor, actors_iter.ptr());
                if (botw::abi::call<u32>(kByamlTryGetIterByKey, group_iter.ptr(), actors_iter.ptr(),
                                         botw::guest_to_host<const char>(0x102a46e8u)) == 0u) {
                    return false;
                }

                for (s32 j = 0; j < actors_iter->getSize() - 1; ++j) {
                    botw::GuestLocal<al::ByamlIter> actor_iter;
                    botw::abi::call<void>(kByamlIterDefaultCtor, actor_iter.ptr());
                    if (botw::abi::call<u32>(kByamlTryGetIterByIndex, actors_iter.ptr(),
                                             actor_iter.ptr(), j) == 0u) {
                        return false;
                    }

                    botw::GuestLocal<gptr<const char>> actor_name;
                    if (!actor_iter->tryGetStringByKey(
                            reinterpret_cast<const char**>(actor_name.ptr()),
                            botw::guest_to_host<const char>(0x102a46f0u))) {
                        return false;
                    }

                    botw::GuestLocal<be<f32>> point;
                    if (botw::abi::call<u32>(kByamlTryGetFloatByKey, actor_iter.ptr(), point.ptr(),
                                             botw::guest_to_host<const char>(0x102a46e0u)) == 0u) {
                        return false;
                    }

                    if (!(static_cast<f32>(*point) < static_cast<f32>(mWeaponPoints)))
                        continue;

                    botw::GuestLocal<sead::SafeString> candidate(actor_name->get());
                    if (!name->isEqual(*candidate))
                        continue;

                    botw::GuestLocal<al::ByamlIter> next_iter;
                    botw::abi::call<void>(kByamlIterDefaultCtor, next_iter.ptr());
                    for (s32 k = j + 1; k < actors_iter->getSize(); ++k) {
                        if (botw::abi::call<u32>(kByamlTryGetIterByIndex, actors_iter.ptr(),
                                                 next_iter.ptr(), k) == 0u) {
                            return false;
                        }
                        botw::GuestLocal<be<f32>> next_point;
                        if (botw::abi::call<u32>(
                                kByamlTryGetFloatByKey, next_iter.ptr(), next_point.ptr(),
                                botw::guest_to_host<const char>(0x102a46e0u)) == 0u) {
                            return false;
                        }
                        if (!(static_cast<f32>(mWeaponPoints) > static_cast<f32>(*next_point)))
                            break;
                    }

                    botw::GuestLocal<gptr<const char>> out_str;
                    if (!next_iter->tryGetStringByKey(
                            reinterpret_cast<const char**>(out_str.ptr()),
                            botw::guest_to_host<const char>(0x102a46f0u))) {
                        return false;
                    }
                    botw::GuestLocal<gptr<const char>> unused;
                    if (!group_iter->tryGetStringByKey(
                            reinterpret_cast<const char**>(unused.ptr()),
                            botw::guest_to_host<const char>(0x102a46c8u))) {
                        return false;
                    }
                    *out_name = *out_str;
                    return true;
                }
            }
        }
    }

    if (!starts_with_rodata(name->cstr(), 0x102a46f8u))
        return false;

    botw::GuestLocal<be<s32>> mode(0);
    botw::GuestLocal<sead::SafeString> mode_key(botw::guest_to_host<const char>(0x102a4700u));
    const u32 got_mode =
        botw::abi::call<u32>(kParseParamS32, actor_bytes + 0x1cu, mode.ptr(), mode_key.ptr());
    if (got_mode == 0u || static_cast<s32>(*mode) <= 0)
        return false;

    botw::GuestLocal<be<s32>> rank_val(0);
    botw::GuestLocal<sead::SafeString> rank_key(botw::guest_to_host<const char>(0x102a4710u));
    if (botw::abi::call<u32>(kParseParamS32, actor_bytes + 0x1cu, rank_val.ptr(), rank_key.ptr()) !=
        1u) {
        return false;
    }

    const char* actor_name = botw::abi::call<const char*>(kGetActorName, actor_data);
    botw::GuestLocal<sead::SafeString> ss_actor_name(actor_name);
    const s32 mapped_rank =
        botw::abi::call<s32>(kMapWeaponRank, static_cast<s32>(*rank_val), ss_actor_name.ptr());

    const char* actor_name2 = botw::abi::call<const char*>(kGetActorName, actor_data);
    botw::GuestLocal<sead::SafeString> ss_actor_name2(actor_name2);
    botw::GuestLocal<gptr<const char>> scaled_name;
    botw::GuestLocal<be<s32>> scaled_mod;
    if (!scaleWeapon(ss_actor_name2.ptr(), mapped_rank, scaled_name.ptr(), scaled_mod.ptr(),
                     nullptr)) {
        return false;
    }

    botw::GuestLocal<be<s32>> mod_copy(*scaled_mod);
    botw::GuestLocal<sead::SafeString> pack_key(botw::guest_to_host<const char>(0x102a4710u));
    botw::abi::call<void>(kParamPackSetParam, static_cast<u8*>(param_pack) + 4u, mod_copy.ptr(),
                          pack_key.ptr(), 4u, 0u);
    *out_name = *scaled_name;
    return true;
#else
    (void)name;
    (void)actor_data;
    (void)out_name;
    (void)param_pack;
    (void)pos;
    return false;
#endif
}

void LevelSensor::calculatePoints() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterDefaultCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kGdtGetS32 = 0x0320fadcu;
    constexpr u32 kGdtGetBool = 0x0320fa14u;
    constexpr u32 kGdtMgrInstance = 0x1046d5b0u;

    struct ByamlIterStorage {
        u8 data[0x08];
    };

    f32 total = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102a4650u));
    const f32 override_pts = static_cast<f32>(mOverridePoints);
    if (override_pts < total) {
        botw::GuestLocal<ByamlIterStorage> flags_iter;
        botw::abi::call<void>(kByamlIterDefaultCtor, flags_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), flags_iter.ptr(),
                                 botw::guest_to_host<const char>(0x102a4740u)) == 0u) {
            return;
        }

        for (s32 i = 0; i < botw::abi::call<s32>(kByamlGetSize, flags_iter.ptr()); ++i) {
            botw::GuestLocal<ByamlIterStorage> entry_iter;
            botw::abi::call<void>(kByamlIterDefaultCtor, entry_iter.ptr());
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, flags_iter.ptr(), entry_iter.ptr(),
                                     i) == 0u) {
                return;
            }

            botw::GuestLocal<gptr<const char>> name_ptr;
            if (botw::abi::call<u32>(kByamlTryGetStringByKey, entry_iter.ptr(), name_ptr.ptr(),
                                     botw::guest_to_host<const char>(0x102a4748u)) == 0u) {
                return;
            }

            botw::GuestLocal<be<s32>> count(0);
            botw::GuestLocal<sead::SafeString> ss_name(name_ptr->get());
            auto* gdt_mgr = botw::guest_to_host<gptr<u8>>(kGdtMgrInstance)->get();
            auto* flag_buf = reinterpret_cast<gptr<gptr<void>>*>(gdt_mgr + 0x710)->get();
            const u32 got_s32 =
                botw::abi::call<u32>(kGdtGetS32, flag_buf->get(), count.ptr(), ss_name.ptr(),
                                     static_cast<u32>(gdt_mgr[0x714]), 1u);
            if ((got_s32 ^ 1u) != 0u) {
                botw::GuestLocal<be<u8>> bval(0);
                botw::GuestLocal<sead::SafeString> ss_name2(name_ptr->get());
                auto* gdt_mgr2 = botw::guest_to_host<gptr<u8>>(kGdtMgrInstance)->get();
                auto* flag_buf2 = reinterpret_cast<gptr<gptr<void>>*>(gdt_mgr2 + 0x710)->get();
                if (botw::abi::call<u32>(kGdtGetBool, flag_buf2->get(), bval.ptr(), ss_name2.ptr(),
                                         static_cast<u32>(gdt_mgr2[0x714]), 1u) != 0u &&
                    static_cast<u8>(*bval) != 0u) {
                    *count = 1;
                    botw::GuestLocal<be<f32>> pt;
                    if (botw::abi::call<u32>(kByamlTryGetFloatByKey, entry_iter.ptr(), pt.ptr(),
                                             botw::guest_to_host<const char>(0x102a4738u)) == 0u) {
                        return;
                    }
                    total = std::fma(static_cast<f32>(*pt),
                                     static_cast<f32>(static_cast<s32>(*count)), total);
                }
            } else if (static_cast<s32>(*count) > 0) {
                botw::GuestLocal<be<f32>> pt;
                if (botw::abi::call<u32>(kByamlTryGetFloatByKey, entry_iter.ptr(), pt.ptr(),
                                         botw::guest_to_host<const char>(0x102a4738u)) == 0u) {
                    return;
                }
                total = std::fma(static_cast<f32>(*pt), static_cast<f32>(static_cast<s32>(*count)),
                                 total);
            }
        }
        mPoints = total;
    } else {
        mPoints = override_pts;
    }

    botw::GuestLocal<ByamlIterStorage> setting_iter;
    botw::abi::call<void>(kByamlIterDefaultCtor, setting_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), setting_iter.ptr(),
                             botw::guest_to_host<const char>(0x102a4730u)) != 0u) {
        botw::GuestLocal<be<f32>> mul1;
        botw::GuestLocal<be<f32>> mul2;
        if (botw::abi::call<u32>(kByamlTryGetFloatByKey, setting_iter.ptr(), mul1.ptr(),
                                 botw::guest_to_host<const char>(0x102a4750u)) != 0u &&
            botw::abi::call<u32>(kByamlTryGetFloatByKey, setting_iter.ptr(), mul2.ptr(),
                                 botw::guest_to_host<const char>(0x102a4764u)) != 0u) {
            const f32 pts = static_cast<f32>(mPoints);
            mEnemyPoints = pts * static_cast<f32>(*mul1);
            mWeaponPoints = pts * static_cast<f32>(*mul2);
        }
    }
#endif
}

BOTW_EXPORT(0x032afc6c, &LevelSensor::init);
BOTW_EXPORT(0x032afe0c, &LevelSensor::scaleWeapon);
BOTW_EXPORT(0x032b037c, &LevelSensor::scaleActor);
BOTW_EXPORT(0x032b0854, &LevelSensor::calculatePoints);

} // namespace ksys::eco
