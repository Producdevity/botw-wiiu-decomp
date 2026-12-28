// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCWander.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

inline void copyNpcPosBits(sead::Vector3f& dst, const void* actor) {
    std::memcpy(&dst.x, static_cast<const u8*>(actor) + 0x204u, sizeof(f32));
    std::memcpy(&dst.y, static_cast<const u8*>(actor) + 0x214u, sizeof(f32));
    std::memcpy(&dst.z, static_cast<const u8*>(actor) + 0x224u, sizeof(f32));
}

inline void copyNpcVec3Bits(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst, &src, sizeof(sead::Vector3f));
}

inline void clearNpcFlags(void* npc_obj, u32 mask) {
    fieldAt<be<u32>>(npc_obj, 0xb34u) = static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & ~mask;
}

inline bool isActorInactive(const void* actor) {
    return fieldAt<u8>(actor, 0x54u) != 1u &&
           static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f4u)) == 0u &&
           static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f0u)) == 0u;
}

inline bool isActorActive(const void* actor) {
    return fieldAt<u8>(actor, 0x54u) != 1u &&
           (static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f4u)) != 0u ||
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f0u)) != 0u);
}

inline bool isCurrentChildAt(const NPCWander* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

inline bool safeStringsEqualWithNull(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    lhs->callAssureTermination();
    lhs->callAssureTermination();
    const char* const a = lhs->cstr();
    rhs->callAssureTermination();
    const char* const b = rhs->cstr();
    if (a == b)
        return true;
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

inline s32 safeStringLengthWithNull(const sead::SafeString* str, u8 nul) {
    str->callAssureTermination();
    const char* const ptr = str->cstr();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (static_cast<u8>(ptr[i]) == nul)
            return i;
    }
    return 0;
}

inline s32 safeStringFindWithNull(const sead::SafeString* hay, const sead::SafeString* needle) {
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    const s32 hay_len = safeStringLengthWithNull(hay, nul);
    const s32 needle_len = safeStringLengthWithNull(needle, nul);
    const s32 max_start = hay_len - needle_len;
    if (max_start < 0)
        return -1;
    for (s32 i = 0; i <= max_start; ++i) {
        botw::GuestLocal<sead::SafeString> sub(hay->cstr() + i);
        sub->callAssureTermination();
        sub->callAssureTermination();
        const char* const a = sub->cstr();
        needle->callAssureTermination();
        const char* const b = needle->cstr();
        if (a == b || needle_len <= 0)
            return i;
        s32 rem = needle_len;
        const char* pa = a;
        const char* pb = b;
        bool match = false;
        while (*pa == *pb) {
            if (static_cast<u8>(*pa) == nul || --rem == 0) {
                match = true;
                break;
            }
            ++pa;
            ++pb;
        }
        if (match)
            return i;
    }
    return -1;
}

inline f32 invSqrtWithGlobals(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 est_half = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * est_half;
}

inline void writeSafeStringTag32d4(sead::SafeString* dst) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x101332d4u>());
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x101332d8u>());
}

inline void initNpcParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x027d5fe8u);
    fieldAt<be<u32>>(pack, 0x680u) = 0u;
}

inline void finalizeNpcParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027d6084u, 0u, 0u);
}

inline void copyVec3Words(void* dst, const void* src) { std::memcpy(dst, src, 0xcu); }

} // namespace

NPCWander* NPCWander::construct(NPCWander* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCWander*>(action::detail::allocObject(0xb4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027c4a70u, self, arg);
    action::detail::setVtable(self, 0xc, 0x10133784u);

    auto init_str = [&](s32 off) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    };
    action::detail::writeField<u32>(self, 0x4c, 0u);
    action::detail::writeField<u32>(self, 0x50, 0u);
    action::detail::writeField<u32>(self, 0x54, 0u);
    init_str(0x58);
    init_str(0x60);
    init_str(0x68);
    init_str(0x70);
    action::detail::writeField<u32>(self, 0x78, 0u);
    action::detail::writeField<u32>(self, 0x7c, 0u);
    action::detail::writeField<u8>(self, 0x80, 0u);
    action::detail::writeField<u8>(self, 0x81, 0u);
    action::detail::writeField<u8>(self, 0x82, 0u);
    action::detail::writeField<u8>(self, 0x83, 0u);
    action::detail::writeField<u32>(self, 0x84, 0u);
    init_str(0x88);
    init_str(0x90);
    action::detail::writeField<u32>(self, 0x98, action::detail::readGlobal<u32>(0x10133368u));
    return self;
}

bool NPCWander::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf04u, 0x1048cf00u, 0x10133358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10133318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101332f8u>>(type);
}

void NPCWander::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027c4c34u, this, params);

    void* npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    void* sub404 = nullptr;
    void* path_target = nullptr;
    void* path_ctrl = nullptr;
    if (npc_obj == nullptr ||
        (sub404 = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x404u))) == nullptr ||
        (path_target = botw::abi::call<void*>(0x027d1960u, this)) == nullptr ||
        (path_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u))) == nullptr) {
        aiChangeChildRaw(this, rodataStr<0x10133540u>("何もしない"), nullptr);
        setFailed();
        return;
    }

    auto empty_name = sead::SafeString::fromGuestAddr(0x1013353cu);
    botw::GuestLocal<sead::SafeString> empty_str(empty_name);
    void* rain_dest = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), &mRainDestination_s,
                                             empty_str.ptr(), 0u);
    fieldAt<u8>(this, 0x81u) = rain_dest != nullptr ? 1u : 0u;

    if (fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(this, 0x88u)), 0u) == 0u)
        botw::abi::call<void>(0x027d1c34u, this);

    botw::GuestLocal<sead::SafeString> empty_assign_1(empty_name);
    botw::abi::call<void>(0x030b0cb8u, &fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0xb64u),
                          empty_assign_1.ptr());
    botw::GuestLocal<sead::SafeString> empty_assign_2(empty_name);
    botw::abi::call<void>(0x030b0cb8u, &fieldAt<u8>(sub404, 0x60u), empty_assign_2.ptr());
    fieldAt<u8>(sub404, 0xb7u) = 1u;

    if (botw::abi::call<u32>(0x033a5e98u, path_ctrl) == 0u ||
        rawPtr(fieldAt<gptr<u8>>(path_ctrl, 0x1cu)) != path_target) {
        botw::abi::call<void>(0x033a613cu, path_ctrl, path_target, 0.0f);
    }

    npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00400000u) != 0u) {
        botw::abi::call<void>(0x027d1c34u, this);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00400000u);
    } else if (fieldAt<u8>(rawPtr(mIsPathRest_d), 0u) != 0u) {
        void* sub39c = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x39cu));
        void* sub78 = rawPtr(fieldAt<gptr<u8>>(sub39c, 0x78u));
        const u32 count = static_cast<u32>(fieldAt<be<u32>>(sub78, 0x240u));
        u8* entries = rawPtr(fieldAt<gptr<u8>>(sub78, 0x244u));
        if (count > 0x26u)
            entries += 0x98u;
        void* entry = rawPtr(fieldAt<gptr<u8>>(entries, 0u));
        const char* name_ptr = rawPtr(fieldAt<gptr<const char>>(entry, 0xecu));
        botw::GuestLocal<sead::SafeString> name_str(name_ptr);
        if (static_cast<u8>(name_ptr[0]) == 0u ||
            botw::abi::call<u32>(0x02e1cc84u, name_str.ptr(), 0u) == 0u) {
            botw::abi::call<void>(0x027d1c34u, this);
            botw::abi::call<void>(0x027d1c54u, this);
        }
    }

    if (isActorActive(rawPtr(mActor))) {
        if (botw::abi::call<u32>(0x02b1702cu) != 0u)
            botw::abi::call<void>(0x02b16f7cu, rawPtr(mActor));
        botw::abi::call<void>(0x027c4f78u, this, 0u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00100000u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00080000u);
    }

    npc_obj = rawPtr(fieldAt<gptr<u8>>(this, 0x7cu));
    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00100000u) != 0u) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)); phys != nullptr) {
            botw::GuestLocal<be<u32>> layer;
            *layer = 3u;
            botw::abi::call<void>(0x0344a898u, phys, layer.ptr());
        }
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00100000u);
        botw::abi::call<void>(0x027d1d68u, this);
        return;
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(npc_obj, 0xb34u)) & 0x00080000u) != 0u) {
        clearNpcFlags(npc_obj, 0x00100000u);
        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 0u);
        void* sub394 = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
        botw::abi::call<void>(0x027c520cu, this);
        botw::abi::call<void>(0x03713060u, sub394, 9u, 0u);
        aiChangeChildRaw(this, rodataStr<0x10133550u>("身体を起こす"), nullptr);
        return;
    }

    const u32 is_rain = botw::abi::call<u32>(0x02b40030u, 1u);
    fieldAt<u8>(this, 0x80u) = static_cast<u8>(is_rain);
    const u32 go_rain = (fieldAt<u8>(this, 0x81u) != 0u && is_rain != 0u) ? 1u : 0u;

    bool close_to_rain_dest = false;
    u32 path_result = 0u;
    if (isActorActive(rawPtr(mActor))) {
        if (go_rain != 0u) {
            botw::GuestLocal<sead::Vector3f> pos;
            copyNpcPosBits(*pos, rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> rain_pos;
            botw::abi::call<void>(0x027d1b60u, rain_pos.ptr(), this);
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), rain_pos.ptr());
            close_to_rain_dest = dist < 2.0f;
        } else {
            void* cur_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u));
            const f32 param_f1 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x18u));
            const f32 param_f2 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x38u));
            const u32 param_r4 = botw::abi::call<u32>(0x033a63d0u, cur_ctrl);
            const s32 s_flag = static_cast<s8>(fieldAt<u8>(cur_ctrl, 0x40u));
            const f32 param_f3 = static_cast<f32>(s_flag);
            path_result =
                botw::abi::call<u32>(0x027d1f10u, this, param_r4, param_f1, param_f2, param_f3);
        }
    }

    if (isActorInactive(rawPtr(mActor)) || close_to_rain_dest) {
        botw::GuestLocal<sead::Vector3f> target_pos;
        botw::GuestLocal<sead::Vector3f> target_rot;
        bool skip_ground_snap = false;
        if (go_rain != 0u) {
            botw::GuestLocal<sead::Vector3f> rain_pos;
            botw::abi::call<void>(0x027d1b60u, rain_pos.ptr(), this);
            copyNpcVec3Bits(*target_pos, *rain_pos);
            botw::abi::call<void>(0x027d259cu, rain_pos.ptr(), this);
            target_rot->x = 0.0f;
            std::memcpy(&target_rot->y, &rain_pos->y, sizeof(f32));
            target_rot->z = 0.0f;
            skip_ground_snap = botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) != 0u;
        } else {
            botw::GuestLocal<sead::Vector3f> pt_pos;
            botw::abi::call<void>(0x0314e300u, pt_pos.ptr(), path_target, 0.0f);
            copyNpcVec3Bits(*target_pos, *pt_pos);
            void* pt_rot = botw::abi::call<void*>(0x0314db80u, path_target, 0u);
            target_rot->x = 0.0f;
            std::memcpy(&target_rot->y, static_cast<const u8*>(pt_rot) + 4u, sizeof(f32));
            target_rot->z = 0.0f;
            skip_ground_snap = botw::abi::call<u32>(0x02b4006cu, rawPtr(mActor)) != 0u;
        }

        if (!skip_ground_snap) {
            botw::GuestLocal<sead::Vector3f> ray_start;
            copyNpcVec3Bits(*ray_start, *target_pos);
            ray_start->y = static_cast<f32>(ray_start->y) + 0.5f;

            botw::GuestLocal<sead::Vector3f> ray_end;
            copyNpcVec3Bits(*ray_end, *target_pos);
            ray_end->y = (static_cast<f32>(target_pos->y) + 0.5f) - 2.0f;

            const auto& base_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
            botw::GuestLocal<sead::Vector3f> local_offset;
            copyNpcVec3Bits(*local_offset, base_vec);
            local_offset->z = static_cast<f32>(local_offset->z) + 0.01f;

            botw::GuestLocal<LocalStorage<0x30u>> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), target_rot.ptr());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), local_offset.ptr(),
                                  local_offset.ptr());

            ray_end->x = static_cast<f32>(ray_end->x) + static_cast<f32>(local_offset->x);
            ray_end->y = static_cast<f32>(ray_end->y) + static_cast<f32>(local_offset->y);
            ray_end->z = static_cast<f32>(ray_end->z) + static_cast<f32>(local_offset->z);

            botw::GuestLocal<be<u32>> query_flag;
            *query_flag = 2u;
            botw::GuestLocal<LocalStorage<0x90u>> query_obj;
            botw::abi::call<void>(0x034cc1f8u, query_obj.ptr(), 0u, query_flag.ptr());
            botw::abi::call<void>(0x033a5600u, query_obj.ptr());
            botw::abi::call<void>(0x034c9df4u, query_obj.ptr(), ray_start.ptr(), ray_end.ptr());
            if (botw::abi::call<u32>(0x034cc2ccu, query_obj.ptr(), 0u) != 0u) {
                botw::GuestLocal<sead::Vector3f> hit_pos;
                botw::abi::call<void>(0x034c9f68u, query_obj.ptr(), hit_pos.ptr());
                std::memcpy(&target_pos->y, &hit_pos->y, sizeof(f32));
            }
            botw::abi::call<void>(0x034cc278u, query_obj.ptr(), 2u);
        }

        botw::GuestLocal<LocalStorage<0x30u>> mtx;
        void* cur_actor = rawPtr(mActor);
        botw::abi::call<void>(0x0243f28cu, mtx.ptr(), &fieldAt<u8>(cur_actor, 0x274u),
                              target_rot.ptr(), target_pos.ptr());
        cur_actor = rawPtr(mActor);
        virtualCall<void>(cur_actor, 0xe8u, 0x54u, mtx.ptr(), 1u, 1u);
        botw::abi::call<void>(0x037b4ddcu, cur_actor);
        botw::abi::call<void>(0x027d2634u, this, 1u, go_rain);
        botw::abi::call<void>(0x027c4eb0u, this, 1u, go_rain);
        botw::abi::call<void>(0x027c4d04u, this, 1u, go_rain);
        botw::abi::call<void>(0x027d2980u, this);
    }

    if (go_rain != 0u) {
        botw::abi::call<void>(0x027d2f94u, this);
        return;
    }
    if (path_result == 0u)
        botw::abi::call<void>(0x027d32a8u, this);
}

void NPCWander::calc_() {
    botw::abi::call<void>(0x027c4c54u, this);
    if (virtualCall<u32>(this, 0x0cu, 3u) != 0u ||
        rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)) == nullptr)
        return;

    if (fieldAt<u8>(this, 0x83u) != 0u && botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) != 0u) {
        fieldAt<u8>(this, 0x83u) = 0u;
        botw::abi::call<void>(0x027d2634u, this, 1u, 0u);
        botw::abi::call<void>(0x027c4eb0u, this, 1u, 0u);
        botw::abi::call<void>(0x027d2980u, this);
    }

    if (fieldAt<u8>(this, 0x81u) != 0u) {
        const u32 is_rain_raw = botw::abi::call<u32>(0x02b40030u, 1u);
        const u8 is_rain = static_cast<u8>(is_rain_raw);
        if (is_rain_raw != 0u) {
            if (fieldAt<u8>(this, 0x80u) == 0u) {
                const bool can_switch =
                    isCurrentChildAt(this, 0x10133598u) || isCurrentChildAt(this, 0x101335e0u) ||
                    isCurrentChildAt(this, 0x101335a0u) || isCurrentChildAt(this, 0x10133638u) ||
                    isCurrentChildAt(this, 0x1013364cu) || isCurrentChildAt(this, 0x1013365cu) ||
                    isCurrentChildAt(this, 0x101335a8u);
                if (can_switch) {
                    fieldAt<u8>(this, 0x80u) = is_rain;
                    botw::abi::call<void>(0x027d2c1cu, this);
                }
            }
        } else if (fieldAt<u8>(this, 0x80u) != 0u) {
            const bool can_switch =
                isCurrentChildAt(this, 0x10133678u) || isCurrentChildAt(this, 0x101335a0u) ||
                isCurrentChildAt(this, 0x10133638u) || isCurrentChildAt(this, 0x1013364cu) ||
                isCurrentChildAt(this, 0x101335f8u);
            if (can_switch) {
                fieldAt<u8>(this, 0x80u) = 0u;
                fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x591u) = 0u;
                botw::abi::call<void>(0x027d32a8u, this);
            }
        }
        fieldAt<u8>(this, 0x80u) = is_rain;
    }

    if (isCurrentChildAt(this, 0x10133598u) || isCurrentChildAt(this, 0x10133678u)) {
        botw::abi::call<void>(0x027c5134u, this);
    } else {
        botw::abi::call<void>(0x0379c1b4u, rawPtr(mActor), 0x34u, 0u);
    }

    if (isCurrentChildAt(this, 0x101335a8u) || isCurrentChildAt(this, 0x1013365cu)) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u)
            botw::abi::call<void>(0x027d32a8u, this);
        return;
    }

    if (isCurrentChildAt(this, 0x101335f8u)) {
        if (fieldAt<u8>(this, 0x80u) == 0u) {
            botw::abi::call<void>(0x027d32a8u, this);
            return;
        }
        botw::GuestLocal<sead::Vector3f> pos;
        copyNpcPosBits(*pos, rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> rain_pos;
        botw::abi::call<void>(0x027d1b60u, rain_pos.ptr(), this);
        const f32 dist_sq = botw::abi::call<f32>(0x03c6fcc8u, pos.ptr(), rain_pos.ptr());
        const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x1013358cu>());
        if (!(dist_sq < threshold))
            botw::abi::call<void>(0x027d2c1cu, this);
        return;
    }

    if (isCurrentChildAt(this, 0x10133598u)) {
        void* as_ctrl = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        botw::GuestLocal<sead::SafeString> cur_as_copy(cur_as->cstr());
        botw::GuestLocal<sead::SafeString> needle_35b0(
            sead::SafeString::fromGuestAddr(0x101335b0u));
        bool matched = safeStringFindWithNull(cur_as_copy.ptr(), needle_35b0.ptr()) != -1;
        if (!matched) {
            botw::GuestLocal<sead::SafeString> needle_3594(
                sead::SafeString::fromGuestAddr(0x10133594u));
            matched = safeStringFindWithNull(cur_as_copy.ptr(), needle_3594.ptr()) != -1;
        }
        if (matched) {
            const auto* cur_as_check = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u, 0u);
            botw::GuestLocal<sead::SafeString> needle_35b8(
                sead::SafeString::fromGuestAddr(0x101335b8u));
            if (safeStringFindWithNull(cur_as_check, needle_35b8.ptr()) == -1) {
                auto* anim_key =
                    reinterpret_cast<const sead::SafeString*>(reinterpret_cast<u8*>(this) + 0x88u);
                anim_key->callAssureTermination();
                botw::abi::call<void>(0x037b8798u, this, anim_key->cstr(), 1u, 0u, 0u);
            }
        }

        if (botw::abi::call<u32>(0x027d3db8u, this) != 0u) {
            void* path_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u));
            const f32 speed_param =
                static_cast<f32>(static_cast<s8>(fieldAt<u8>(path_ctrl, 0x40u)));
            const u32 should_update = botw::abi::call<u32>(0x027d3bbcu, this);
            void* target_obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
            if (target_obj != nullptr) {
                void* pos_ptr = botw::abi::call<void*>(
                    0x033a6198u, rawPtr(fieldAt<gptr<u8>>(this, 0x84u)) + 0x20u);
                botw::abi::call<void>(0x034676b4u, target_obj, pos_ptr);
            }
            auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
            void* vec_ptr =
                botw::abi::call<void*>(0x033a6198u, rawPtr(fieldAt<gptr<u8>>(this, 0x84u)) + 0x20u);
            botw::GuestLocal<sead::SafeString> key_3604(
                sead::SafeString::fromGuestAddr(0x10133604u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
            setter->delta = 0;
            setter->index = -1;
            setter->fn_or_vptr_off = 0x027d5f80u;
            child->setDynamicParamImpl<0x027d62d0u>(vec_ptr, key_3604.ptr(), setter.ptr());

            if (botw::abi::call<u32>(0x027d3efcu, this) != 0u || should_update != 0u) {
                void* cur_ctrl = rawPtr(fieldAt<gptr<u8>>(this, 0x84u));
                const f32 p_f1 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x18u));
                const f32 p_f2 = static_cast<f32>(fieldAt<be<f32>>(cur_ctrl, 0x38u));
                const u32 p_r4 = botw::abi::call<u32>(0x033a63d0u, cur_ctrl);
                botw::abi::call<u32>(0x027d1f10u, this, p_r4, p_f1, p_f2, speed_param);
            }
        }

        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 3u) != 0u)
            botw::abi::call<void>(0x027d3f90u, this);
        return;
    }

    const f32 f_zero = static_cast<f32>(botw::global_at<be<f32>, 0x101332d0u>());
    const f32 f_half = static_cast<f32>(botw::global_at<be<f32>, 0x101334fcu>());
    if (isCurrentChildAt(this, 0x10133678u)) {
        if (fieldAt<u8>(this, 0x80u) == 0u) {
            botw::abi::call<void>(0x027d32a8u, this);
            return;
        }
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) == 0u) {
            child = virtualCall<void*>(this, 0x0cu, 25u);
            if (virtualCall<u32>(child, 0x0cu, 3u) != 0u)
                botw::abi::call<void>(0x027d3f90u, this);
            return;
        }

        botw::GuestLocal<sead::Vector3f> tmp_vec;
        botw::abi::call<void>(0x027d1b60u, tmp_vec.ptr(), this);
        copyVec3Words(&fieldAt<u8>(this, 0x9cu), tmp_vec.ptr());
        botw::abi::call<void>(0x027d259cu, tmp_vec.ptr(), this);
        copyVec3Words(&fieldAt<u8>(this, 0xa8u), tmp_vec.ptr());

        botw::GuestLocal<sead::Vector3f> actor_pos;
        copyNpcPosBits(*actor_pos, rawPtr(mActor));
        const f32 dx =
            static_cast<f32>(actor_pos->x) - static_cast<f32>(fieldAt<be<f32>>(this, 0x9cu));
        const f32 dz =
            static_cast<f32>(actor_pos->z) - static_cast<f32>(fieldAt<be<f32>>(this, 0xa4u));
        const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
        const f32 f_three = static_cast<f32>(botw::global_at<be<f32>, 0x10133500u>());
        const f32 inv_dist =
            dist_sq > f_zero ? invSqrtWithGlobals(dist_sq, f_half, f_three) : f_zero;
        const f32 dist = inv_dist * dist_sq;

        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initNpcParamPack(pack.ptr());
        botw::GuestLocal<sead::SafeString> key_3604(sead::SafeString::fromGuestAddr(0x10133604u));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x9cu), *key_3604, -1);

        void* as_ctrl = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        botw::GuestLocal<sead::SafeString> cur_as_str(cur_as->cstr());
        botw::GuestLocal<sead::SafeString> tag_32d4;
        writeSafeStringTag32d4(tag_32d4.ptr());
        const u32 has_tag =
            botw::abi::call<u32>(0x0370f324u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)),
                                 0x16u, 0u, 0u, 0u, tag_32d4.ptr(), 1u);
        botw::GuestLocal<sead::SafeString> as_name(has_tag != 0u ? cur_as_str->cstr()
                                                                 : rodataStr<0x10133694u>(""));

        void* sub404 = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x404u));
        const auto* sub_str =
            reinterpret_cast<const sead::SafeString*>(static_cast<const u8*>(sub404) + 0x128u);
        botw::GuestLocal<sead::SafeString> cmp_35c0(sead::SafeString::fromGuestAddr(0x101335c0u));
        if (safeStringsEqualWithNull(sub_str, cmp_35c0.ptr())) {
            if (dist > f_half) {
                fieldAt<u8>(this, 0x82u) = 1u;
                botw::abi::call<void>(0x030b0cb8u, as_name.ptr(), cur_as_str.ptr());
            } else {
                fieldAt<u8>(this, 0x82u) = 0u;
            }
            if (botw::abi::call<u32>(0x02b40c58u, rawPtr(mActor)) == 0u) {
                botw::GuestLocal<sead::SafeString> str_35b0(
                    sead::SafeString::fromGuestAddr(0x101335b0u));
                botw::abi::call<void>(0x030b0cb8u, as_name.ptr(), str_35b0.ptr());
            }
            botw::GuestLocal<sead::SafeString> key_35c8(
                sead::SafeString::fromGuestAddr(0x101335c8u));
            as_name->callAssureTermination();
            botw::abi::call<void>(0x030ec604u, pack.ptr(), as_name->cstr(), key_35c8.ptr(), 0u,
                                  0xffffffffu);
            botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x10133638u>(""),
                                  pack.ptr());
        } else {
            botw::abi::call<void>(0x037b8798u, this, rodataStr<0x10133694u>(""), 0u, 0u, 0u);
            botw::GuestLocal<sead::SafeString> key_36a0(
                sead::SafeString::fromGuestAddr(0x101336a0u));
            as_name->callAssureTermination();
            botw::abi::call<void>(0x030ec604u, pack.ptr(), as_name->cstr(), key_36a0.ptr(), 0u,
                                  0xffffffffu);
            botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x101335a0u>(""),
                                  pack.ptr());
        }
        finalizeNpcParamPack(pack.ptr());
        return;
    }

    if (isCurrentChildAt(this, 0x101335e0u)) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u) {
            botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
            initNpcParamPack(pack.ptr());
            botw::GuestLocal<sead::SafeString> key_3604(
                sead::SafeString::fromGuestAddr(0x10133604u));
            pack->addVec3(fieldAt<sead::Vector3f>(this, 0x9cu), *key_3604, -1);
            botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x101335a0u>(""),
                                  pack.ptr());
            finalizeNpcParamPack(pack.ptr());
            return;
        }
        child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 3u) != 0u)
            botw::abi::call<void>(0x027d3f90u, this);
        return;
    }

    if (isCurrentChildAt(this, 0x101335a0u)) {
        bool ready = true;
        void* as_ctrl = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_3694(
            sead::SafeString::fromGuestAddr(0x10133694u));
        if (!safeStringsEqualWithNull(cur_as, target_3694.ptr()) ||
            botw::abi::call<u32>(0x0370e3bcu, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u,
                                 0u) == 0u) {
            if (botw::abi::call<u32>(0x0370e3f4u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)),
                                     0u, 0u, f_zero) == 0u) {
                ready = false;
            }
        }
        if (ready)
            botw::abi::call<void>(0x027d2e8cu, this);
        return;
    }

    if (isCurrentChildAt(this, 0x10133638u)) {
        botw::GuestLocal<sead::Vector3f> actor_pos;
        copyNpcPosBits(*actor_pos, rawPtr(mActor));
        const f32 dist =
            botw::abi::call<f32>(0x027d5ee0u, actor_pos.ptr(), &fieldAt<u8>(this, 0x9cu));
        if (fieldAt<u8>(this, 0x82u) != 0u && dist < f_half) {
            const f32 angle_limit = static_cast<f32>(botw::global_at<be<f32>, 0x10133504u>());
            if (botw::abi::call<u32>(0x02b66890u, &fieldAt<u8>(this, 0x9cu),
                                     &fieldAt<u8>(rawPtr(mActor), 0x1f8u), angle_limit) != 0u) {
                fieldAt<u8>(this, 0x82u) = 0u;
                botw::GuestLocal<sead::SafeString> tag_32d4;
                writeSafeStringTag32d4(tag_32d4.ptr());
                if (botw::abi::call<u32>(0x0370f324u,
                                         rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0x16u,
                                         0u, 0u, 0u, tag_32d4.ptr(), 1u) == 0u) {
                    botw::abi::call<void>(0x037b8798u, this, rodataStr<0x10133694u>(""), 0u, 0u,
                                          0u);
                }
            }
        }

        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_3694(
            sead::SafeString::fromGuestAddr(0x10133694u));
        if (safeStringsEqualWithNull(cur_as, target_3694.ptr()) &&
            botw::abi::call<u32>(0x0370e3bcu, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x037b8798u, this, rodataStr<0x101335b0u>(""), 1u, 0u, 0u);
        }

        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
            botw::abi::call<void>(0x027d2e8cu, this);
        } else if (dist > static_cast<f32>(botw::global_at<be<f32>, 0x10133590u>())) {
            botw::abi::call<void>(0x027d2f94u, this);
        }
        return;
    }

    if (isCurrentChildAt(this, 0x1013364cu)) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u) {
            if (fieldAt<u8>(this, 0x81u) != 0u && fieldAt<u8>(this, 0x80u) != 0u) {
                botw::abi::call<void>(0x027d2d40u, this);
                return;
            }
            const f32 wait_time = static_cast<f32>(fieldAt<be<f32>>(this, 0x98u));
            if (wait_time > f_zero) {
                botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
                initNpcParamPack(pack.ptr());
                botw::GuestLocal<sead::SafeString> key_36b0(
                    sead::SafeString::fromGuestAddr(0x101336b0u));
                botw::abi::call<void>(0x030ec67cu, pack.ptr(), toS32(wait_time), key_36b0.ptr(),
                                      0xffffffffu);
                botw::GuestLocal<sead::SafeString> key_3610(
                    sead::SafeString::fromGuestAddr(0x10133610u));
                auto* str90 =
                    reinterpret_cast<const sead::SafeString*>(reinterpret_cast<u8*>(this) + 0x90u);
                str90->callAssureTermination();
                botw::abi::call<void>(0x030ec604u, pack.ptr(), str90->cstr(), key_3610.ptr(), 0u,
                                      0xffffffffu);
                botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x1013365cu>(""),
                                      pack.ptr());
                finalizeNpcParamPack(pack.ptr());
                return;
            }
            const char* str90_cstr = rawPtr(fieldAt<gptr<const char>>(this, 0x90u));
            if (static_cast<u8>(str90_cstr[0]) != botw::global_at<u8, 0x10263a00u>()) {
                botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
                initNpcParamPack(pack.ptr());
                botw::GuestLocal<sead::SafeString> key_36a0(
                    sead::SafeString::fromGuestAddr(0x101336a0u));
                auto* str90 =
                    reinterpret_cast<const sead::SafeString*>(reinterpret_cast<u8*>(this) + 0x90u);
                str90->callAssureTermination();
                botw::abi::call<void>(0x030ec604u, pack.ptr(), str90->cstr(), key_36a0.ptr(), 0u,
                                      0xffffffffu);
                botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x101335a8u>(""),
                                      pack.ptr());
                finalizeNpcParamPack(pack.ptr());
            }
        }
        return;
    }

    if (isCurrentChildAt(this, 0x101336c0u)) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u)
            botw::abi::call<void>(0x027d1d68u, this);
        return;
    }

    if (isCurrentChildAt(this, 0x101336d4u) || isCurrentChildAt(this, 0x1013361cu)) {
        if (botw::abi::call<u32>(0x0370e3bcu, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u,
                                 0u) == 0u) {
            return;
        }
        if (botw::abi::call<u32>(0x02b1702cu, rawPtr(mActor)) != 0u)
            botw::abi::call<void>(0x02b16f7cu, rawPtr(mActor));

        bool is_ready = true;
        if (botw::abi::call<u32>(0x0370f0d8u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)),
                                 0x42u, 0x1fu, 0u) != 0u) {
            const auto* cur_as = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0u, 0u, 1u);
            botw::GuestLocal<sead::SafeString> target_3628(
                sead::SafeString::fromGuestAddr(0x10133628u));
            if (!safeStringsEqualWithNull(cur_as, target_3628.ptr()))
                is_ready = false;
        }

        if (!is_ready) {
            if (botw::abi::call<u32>(0x02c1b6c0u, rawPtr(mActor), 0u) != 0u) {
                botw::GuestLocal<sead::SafeString> name_3628(
                    sead::SafeString::fromGuestAddr(0x10133628u));
                const f32 blend = static_cast<f32>(botw::global_at<be<f32>, 0x10133368u>());
                botw::abi::call<void>(0x0370dcf8u,
                                      rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)),
                                      name_3628.ptr(), 0u, 0u, 1u, blend, blend);
            }
            return;
        }

        botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
        clearNpcFlags(rawPtr(fieldAt<gptr<u8>>(this, 0x7cu)), 0x00080000u);
        botw::abi::call<void>(0x03713120u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)), 0x42u,
                              0x20u, 0u, 1u);
        if (fieldAt<u8>(this, 0x81u) != 0u && botw::abi::call<u32>(0x02b40030u, 1u) != 0u)
            botw::abi::call<void>(0x027d2f94u, this);
        else
            botw::abi::call<void>(0x027d32a8u, this);
        return;
    }

    if (isCurrentChildAt(this, 0x101336f0u)) {
        void* child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 4u) != 0u) {
            if (fieldAt<u8>(this, 0x81u) != 0u && botw::abi::call<u32>(0x02b40030u, 1u) != 0u)
                botw::abi::call<void>(0x027d2f94u, this);
            else
                botw::abi::call<void>(0x027d32a8u, this);
            return;
        }
        child = virtualCall<void*>(this, 0x0cu, 25u);
        if (virtualCall<u32>(child, 0x0cu, 3u) != 0u)
            botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x101335d0u>(""), nullptr);
    }
}

void NPCWander::leave_() { botw::abi::tail_call<void>(0x027c4c70u, this); }

void NPCWander::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mRainWaitTime_s, "RainWaitTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRailUpdateDistRate_s, "RailUpdateDistRate");
    getStaticParam(&mRainDestination_s, "RainDestination");
    getStaticParam(&mNormalASKeyName_s, "NormalASKeyName");
    getStaticParam(&mRainASKeyName_s, "RainASKeyName");
    getStaticParam(&mRailUniqueName_s, "RailUniqueName");
    getDynamicParam(&mIsPathRest_d, "IsPathRest");
}

BOTW_EXPORT(0x027d16a8, &NPCWander::construct);
BOTW_EXPORT(0x027d33bc, &NPCWander::enter_);
BOTW_EXPORT(0x027d405c, &NPCWander::calc_);
BOTW_EXPORT(0x027d6464, &NPCWander::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d1844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027c4bd0u>);
BOTW_EXPORT(0x027d5c3c, &NPCWander::leave_);
BOTW_EXPORT(0x027d5c40, &NPCWander::loadParams_);

} // namespace uking::ai
