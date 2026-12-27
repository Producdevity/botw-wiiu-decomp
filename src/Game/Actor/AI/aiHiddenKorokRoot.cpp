// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenKorokRoot.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

inline f32 invSqrtSafe(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    return std::fmaf(-est_sq, x, three) * (est * half);
}

inline u32 guestAddrOf(const void* ptr) noexcept {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

inline s32 calcBoundedLength(const u8* str, u8 terminator) {
    s32 len = 0;
    while (*str != terminator) {
        ++len;
        ++str;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

inline bool safeStringContains(sead::SafeString* hay, u8 terminator) {
    botw::GuestLocal<sead::SafeString> needle(rodataStr<0x1010e2bcu>(""));

    virtualCall<void>(hay, 0x4u, 2u);
    const u32 hay_raw = static_cast<u32>(fieldAt<be<u32>>(hay, 0x0u));
    const s32 hay_len = calcBoundedLength(ptrFromGuest<const u8>(hay_raw), terminator);

    virtualCall<void>(needle.ptr(), 0x4u, 2u);
    const u32 needle_init_raw = static_cast<u32>(fieldAt<be<u32>>(needle.ptr(), 0x0u));
    const s32 needle_len = calcBoundedLength(ptrFromGuest<const u8>(needle_init_raw), terminator);

    const s32 max_offset = hay_len - needle_len;
    if (max_offset < 0)
        return false;

    for (s32 offset = 0; offset <= max_offset; ++offset) {
        botw::GuestLocal<LocalStorage<0x8u>> sub;
        fieldAt<be<u32>>(sub.ptr(), 0x0u) =
            static_cast<u32>(fieldAt<be<u32>>(hay, 0x0u)) + static_cast<u32>(offset);
        fieldAt<be<u32>>(sub.ptr(), 0x4u) = 0x10263910u;

        virtualCall<void>(sub.ptr(), 0x4u, 2u);
        virtualCall<void>(sub.ptr(), 0x4u, 2u);
        virtualCall<void>(needle.ptr(), 0x4u, 2u);

        const u32 sub_raw = static_cast<u32>(fieldAt<be<u32>>(sub.ptr(), 0x0u));
        const u32 needle_raw = static_cast<u32>(fieldAt<be<u32>>(needle.ptr(), 0x0u));
        if (sub_raw == needle_raw || needle_len <= 0)
            return true;

        const u8* pa = ptrFromGuest<const u8>(sub_raw);
        const u8* pb = ptrFromGuest<const u8>(needle_raw);
        s32 remaining = needle_len;
        bool matched = false;
        while (true) {
            const u8 ca = *pa;
            const u8 cb = *pb;
            if (ca != cb)
                break;
            if (ca == terminator || --remaining == 0) {
                matched = true;
                break;
            }
            ++pa;
            ++pb;
        }
        if (matched)
            return true;
    }
    return false;
}

inline void* nextListNode(void* list_obj, void* cur) {
    const u32 node_off = static_cast<u32>(fieldAt<be<u32>>(list_obj, 0x5cu));
    const u32 next_raw = static_cast<u32>(fieldAt<be<u32>>(cur, static_cast<u32>(node_off + 0x4u)));
    const u32 sentinel_ea = guestAddrOf(list_obj) + 0x50u;
    if (next_raw == sentinel_ea)
        return nullptr;
    return ptrFromGuest<void>(next_raw - node_off);
}

struct KorokMatrix34Raw {
    be<f32> m[12];
};

inline void initIdentityMatrix(KorokMatrix34Raw& mtx) {
    mtx.m[0] = 1.0f;
    mtx.m[1] = 0.0f;
    mtx.m[2] = 0.0f;
    mtx.m[3] = 0.0f;
    mtx.m[4] = 0.0f;
    mtx.m[5] = 1.0f;
    mtx.m[6] = 0.0f;
    mtx.m[7] = 0.0f;
    mtx.m[8] = 0.0f;
    mtx.m[9] = 0.0f;
    mtx.m[10] = 1.0f;
    mtx.m[11] = 0.0f;
}

inline void copyVec3Bits(sead::Vector3f& dst, const void* src, u32 offset) {
    std::memcpy(&dst.x, static_cast<const u8*>(src) + offset, sizeof(f32));
    std::memcpy(&dst.y, static_cast<const u8*>(src) + offset + 0x10u, sizeof(f32));
    std::memcpy(&dst.z, static_cast<const u8*>(src) + offset + 0x20u, sizeof(f32));
}

inline void copyVec3PackedBits(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst, &src, sizeof(sead::Vector3f));
}

inline void pushPhysicsLayer(void* phys, u32 layer) {
    botw::GuestLocal<be<u32>> value;
    *value = layer;
    botw::abi::call<void>(0x0344ba94u, phys, value.ptr());
}

} // namespace

bool HiddenKorokRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c570u, 0x1048c56cu, 0x1010df7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010df04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010def4u>>(type);
}

void HiddenKorokRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = rawPtr(mActor);
    if (actor == nullptr)
        return;

    if (void* sub398 = rawPtr(fieldAt<gptr<u8>>(actor, 0x398u)); sub398 != nullptr) {
        fieldAt<be<u32>>(sub398, 0x90u) =
            static_cast<u32>(fieldAt<be<u32>>(sub398, 0x90u)) & 0xfff7ffffu;
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr)
        return;

    botw::abi::call<void>(0x026a90f8u, this, 0u);
    botw::abi::call<void>(0x02b565d0u, &fieldAt<u8>(this, 0x58u), actor, 0u);
    fieldAt<u8>(this, 0x104u) = 0u;
    if (fieldAt<u8>(this, 0x44u) == 0u)
        fieldAt<u8>(this, 0x44u) = botw::abi::call<u8>(0x0379a9acu, actor);

    if (void* sub3d0 = rawPtr(fieldAt<gptr<u8>>(actor, 0x3d0u)); sub3d0 != nullptr) {
        auto talk_name = sead::SafeString::fromGuestAddr(0x1010e21cu);
        botw::GuestLocal<sead::SafeString> talk_key(talk_name);
        if (void* entry = botw::abi::call<void*>(
                0x03171cd8u, rawPtr(fieldAt<gptr<u8>>(actor, 0x3d0u)), talk_key.ptr())) {
            botw::abi::call<void>(0x03170798u, entry, &fieldAt<u8>(this, 0x114u));
        }

        auto check_name = sead::SafeString::fromGuestAddr(0x1010e214u);
        botw::GuestLocal<sead::SafeString> check_key(check_name);
        if (void* entry = botw::abi::call<void*>(
                0x03171cd8u, rawPtr(fieldAt<gptr<u8>>(actor, 0x3d0u)), check_key.ptr())) {
            botw::abi::call<void>(0x03170798u, entry, &fieldAt<u8>(this, 0x124u));
        }
    }

    auto air_name = sead::SafeString::fromGuestAddr(0x1010e210u);
    botw::GuestLocal<sead::SafeString> air_str(air_name);
    if (mPlacementType_m.isEqual(*air_str)) {
        if (fieldAt<u8>(this, 0x44u) != 0u) {
            auto& init_guard = botw::global_at<be<u32>, 0x104868f4u>();
            auto& type_info = botw::global_at<be<u32>, 0x104868f8u>();
            if (static_cast<u32>(init_guard) == 0u) {
                init_guard = 1u;
                type_info = 0x1010dfacu;
            }
            if (virtualCall<void*>(actor, 0xe8u, 0u, &type_info) != nullptr)
                fieldAt<be<u32>>(actor, 0xb94u) = 0u;
        }
        botw::abi::call<void>(0x0344e880u, phys, 1u);
    }

    botw::GuestLocal<LocalStorage<0x684u>> param_buf;
    botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x026ab210u);
    fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

    auto terror_name = sead::SafeString::fromGuestAddr(0x1010e23cu);
    botw::GuestLocal<sead::SafeString> terror_key(terror_name);
    botw::abi::call<void>(0x030ec860u, param_buf.ptr(), 0u, terror_key.ptr(), -1);

    auto target_name = sead::SafeString::fromGuestAddr(0x1010e24cu);
    botw::GuestLocal<sead::SafeString> target_key(target_name);
    void* target_pos = botw::abi::call<void*>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), target_pos, target_key.ptr(), -1);

    auto* inline_params = reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr());
    auto destroy_buf = [&]() {
        botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x026ab2acu, 0u, 0u);
    };

    if (fieldAt<u8>(this, 0x44u) == 0u) {
        fieldAt<be<u32>>(actor, 0x364u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x20u;
        if (fieldAt<u8>(rawPtr(mIsAppearCheck_m), 0u) != 0u) {
            botw::abi::call<void>(0x0339c020u, actor, 0u);
            botw::abi::call<void>(0x026a90f8u, this, 1u);
            pushPhysicsLayer(phys, 3u);
            pushPhysicsLayer(phys, 4u);
            pushPhysicsLayer(phys, 13u);
            pushPhysicsLayer(phys, 0u);
            pushPhysicsLayer(phys, 1u);
            pushPhysicsLayer(phys, 2u);
            aiChangeChildRaw(this, rodataStr<0x1010e258u>("未出現"), inline_params);
            destroy_buf();
            return;
        }
        if (fieldAt<u8>(rawPtr(mIsInvisibleKorok_m), 0u) != 0u) {
            auto walk_name = sead::SafeString::fromGuestAddr(0x1010e224u);
            botw::GuestLocal<sead::SafeString> walk_key(walk_name);
            botw::abi::call<void>(0x0370dcf8u, rawPtr(fieldAt<gptr<u8>>(actor, 0x394u)),
                                  walk_key.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
            botw::abi::call<void>(0x0339c020u, actor, 0u);
            botw::abi::call<void>(0x026a90f8u, this, 1u);
            pushPhysicsLayer(phys, 3u);
            pushPhysicsLayer(phys, 4u);
            pushPhysicsLayer(phys, 13u);
            pushPhysicsLayer(phys, 0u);
            pushPhysicsLayer(phys, 1u);
            pushPhysicsLayer(phys, 2u);
            aiChangeChildRaw(this, rodataStr<0x1010e22cu>("遁走"), inline_params);
            destroy_buf();
            return;
        }
        botw::abi::call<void>(0x0339c020u, actor, 0u);
        if (fieldAt<u8>(rawPtr(mIsHiddenKorokLiftAppear_m), 0u) != 0u) {
            pushPhysicsLayer(phys, 0u);
            pushPhysicsLayer(phys, 1u);
        }
        aiChangeChildRaw(this, rodataStr<0x1010e258u>("未出現"), inline_params);
        botw::abi::call<void>(0x026a9158u, this);
        destroy_buf();
        return;
    }

    if (fieldAt<u8>(actor, 0x54u) != 1u) {
        sead::Vector3f actor_pos;
        copyVec3Bits(actor_pos, actor, 0x204u);
        const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = static_cast<f32>(player_pos->x) - static_cast<f32>(actor_pos.x);
        dir->y = static_cast<f32>(player_pos->y) - static_cast<f32>(actor_pos.y);
        dir->z = static_cast<f32>(player_pos->z) - static_cast<f32>(actor_pos.z);

        const f32 dz = static_cast<f32>(dir->z);
        const f32 dx = static_cast<f32>(dir->x);
        const f32 sq_len = std::fmaf(dx, dx, dz * dz);
        dir->y = 0.0f;
        if (sq_len > 0.0f) {
            const f32 inv = invSqrt(sq_len);
            dir->x = static_cast<f32>(dir->x) * inv;
            dir->y = static_cast<f32>(dir->y) * inv;
            dir->z = static_cast<f32>(dir->z) * inv;
        }

        botw::GuestLocal<KorokMatrix34Raw> mtx_a;
        botw::GuestLocal<KorokMatrix34Raw> mtx_b;
        botw::GuestLocal<KorokMatrix34Raw> mtx_c;
        initIdentityMatrix(*mtx_a);
        initIdentityMatrix(*mtx_b);
        initIdentityMatrix(*mtx_c);
        botw::abi::call<void>(0x02022aa8u, mtx_b.ptr(), mtx_b.ptr(), dir.ptr());

        botw::GuestLocal<sead::Vector3f> target_pos;
        copyVec3Bits(*target_pos, actor, 0x204u);

        auto ground_name = sead::SafeString::fromGuestAddr(0x1010e234u);
        botw::GuestLocal<sead::SafeString> ground_str(ground_name);
        if (mPlacementType_m.isEqual(*ground_str)) {
            botw::GuestLocal<sead::Vector3f> ray_origin;
            copyVec3PackedBits(*ray_origin, *target_pos);
            ray_origin->y = static_cast<f32>(ray_origin->y) + 1.0f;
            const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();
            botw::GuestLocal<sead::Vector3f> neg_up;
            neg_up->x = -static_cast<f32>(world_up.x);
            neg_up->y = -static_cast<f32>(world_up.y);
            neg_up->z = -static_cast<f32>(world_up.z);
            botw::abi::call<void>(0x02b67150u, target_pos.ptr(), ray_origin.ptr(), neg_up.ptr(),
                                  1.5f);
        }

        const f32 sx = static_cast<f32>(fieldAt<be<f32>>(actor, 0x274u));
        const f32 sy = static_cast<f32>(fieldAt<be<f32>>(actor, 0x278u));
        const f32 sz = static_cast<f32>(fieldAt<be<f32>>(actor, 0x27cu));
        botw::abi::call<void>(0x03c700fcu, mtx_a.ptr(), sx, sy, sz);
        botw::abi::call<void>(0x03c7006cu, mtx_c.ptr(), static_cast<f32>(target_pos->x),
                              static_cast<f32>(target_pos->y), static_cast<f32>(target_pos->z));
        botw::abi::call<void>(0x03c6fe90u, mtx_b.ptr(), mtx_a.ptr(), mtx_a.ptr());
        botw::abi::call<void>(0x03c6fe90u, mtx_c.ptr(), mtx_a.ptr(), mtx_a.ptr());
        virtualCall<void>(actor, 0xe8u, 0x54u, mtx_a.ptr(), 1u, 1u);
        botw::abi::call<void>(0x037b4ddcu, actor);
    }

    if (((static_cast<u32>(fieldAt<be<u32>>(phys, 0xe8u)) >> 16) & 1u) == 0u)
        botw::abi::call<void>(0x0344f3d8u, phys, 1u, -1);
    if (rawPtr(fieldAt<gptr<void>>(this, 0x40u)) != nullptr)
        botw::abi::call<void>(0x0344e77cu, phys);

    aiChangeChildRaw(this, rodataStr<0x1010e264u>("振り向く"), inline_params);
    destroy_buf();
}

void HiddenKorokRoot::calc_() {
    bool skip_child_logic = false;
    if (fieldAt<u8>(this, 0x46u) != 0u) {
        botw::abi::call<void>(0x026a9158u, this);
        skip_child_logic = true;
    } else if (fieldAt<u8>(this, 0x44u) == 0u) {
        skip_child_logic = true;
    }

    if (!skip_child_logic) {
        bool should_enter_wait = false;
        if (aiIsCurrentChildRaw(this, rodataStr<0x1010e294u>(""))) {
            ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
            if (aiIsChildFinished(child))
                should_enter_wait = true;
        }

        if (should_enter_wait) {
            botw::GuestLocal<LocalStorage<0x684u>> param_buf;
            botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x026ab210u);
            fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

            botw::GuestLocal<sead::SafeString> terror_key(rodataStr<0x1010e284u>(""));
            botw::abi::call<void>(0x030ec860u, param_buf.ptr(), 0u, terror_key.ptr(), -1);

            botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1010e2a0u>(""));
            void* target_pos = botw::abi::call<void*>(0x02b62a40u);
            botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), target_pos, target_key.ptr(), -1);

            aiChangeChildRaw(this, rodataStr<0x1010e2acu>(""),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr()));
            botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x026ab2acu, 0u, 0u);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x1010e2acu>(""))) {
            const f32 eps = static_cast<f32>(botw::global_at<be<f32>, 0x1010deb8u>());
            bool hit_detected = false;
            bool skip_contact_scan = false;

            if (botw::abi::call<u32>(0x02c19808u, rawPtr(mActor)) != 0u) {
                hit_detected = true;
                skip_contact_scan = true;
            }

            if (!skip_contact_scan) {
                void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
                void* list_obj = botw::abi::call<void*>(0x0344e810u, phys);
                if (list_obj != nullptr &&
                    static_cast<s32>(fieldAt<be<s32>>(list_obj, 0x58u)) != 0) {
                    const s32 count = static_cast<s32>(fieldAt<be<s32>>(list_obj, 0x58u));
                    const u32 head_raw = static_cast<u32>(fieldAt<be<u32>>(list_obj, 0x54u));
                    void* cur = nullptr;
                    if (count > 0 && head_raw != 0u) {
                        const u32 node_off = static_cast<u32>(fieldAt<be<u32>>(list_obj, 0x5cu));
                        cur = ptrFromGuest<void>(head_raw - node_off);
                    }
                    botw::abi::call<void>(0x030bb7f0u, &fieldAt<u8>(list_obj, 0x8u));

                    if (cur != nullptr) {
                        const u8 terminator = botw::global_at<u8, 0x10263a00u>();
                        const f32 normal_y_limit =
                            static_cast<f32>(botw::global_at<be<f32>, 0x1010e274u>());
                        const f32 override_speed_limit =
                            static_cast<f32>(botw::global_at<be<f32>, 0x1010e278u>());
                        const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x1010debcu>());
                        const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x1010dec0u>());

                        while (cur != nullptr) {
                            const u32 first_word = static_cast<u32>(fieldAt<be<u32>>(cur, 0x0u));
                            const u32 contact_raw = static_cast<u32>(fieldAt<be<u32>>(cur, 0x4u));
                            if (first_word == 0u || contact_raw == 0u) {
                                cur = nextListNode(list_obj, cur);
                                continue;
                            }

                            void* contact = ptrFromGuest<void>(contact_raw);
                            botw::GuestLocal<sead::Vector3f> normal;
                            botw::abi::call<void>(0x03488b40u, normal.ptr(), contact);
                            botw::GuestLocal<sead::Vector3f> vel_buf;
                            botw::abi::call<void>(0x03488b40u, vel_buf.ptr(), contact);
                            const f32 hit_speed = botw::abi::call<f32>(0x03c6fcf0u, vel_buf.ptr());
                            const f32 min_speed =
                                static_cast<f32>(fieldAt<be<f32>>(rawPtr(mPainTalkHitSpeed_s), 0u));
                            if (!(hit_speed > min_speed)) {
                                cur = nextListNode(list_obj, cur);
                                continue;
                            }

                            botw::GuestLocal<sead::SafeString> contact_name(
                                sead::SafeString::NoInitTag{});
                            botw::abi::call<void>(0x03485b3cu, contact, contact_name.ptr());
                            if (safeStringContains(contact_name.ptr(), terminator)) {
                                botw::GuestLocal<sead::Vector3f> override_buf;
                                botw::abi::call<void>(0x03488b40u, override_buf.ptr(), contact);
                                const f32 override_mag =
                                    botw::abi::call<f32>(0x03c6fcf0u, override_buf.ptr());
                                if (!(override_mag > override_speed_limit)) {
                                    cur = nextListNode(list_obj, cur);
                                    continue;
                                }
                            }

                            const f32 nx = static_cast<f32>(normal->x);
                            const f32 ny = static_cast<f32>(normal->y);
                            const f32 nz = static_cast<f32>(normal->z);
                            const f32 normal_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
                            if (normal_sq > eps) {
                                const f32 inv = invSqrtSafe(normal_sq, half, three);
                                normal->x = nx * inv;
                                normal->y = ny * inv;
                                normal->z = nz * inv;
                            }
                            if (!(static_cast<f32>(normal->y) > normal_y_limit)) {
                                hit_detected = true;
                                break;
                            }
                            cur = nextListNode(list_obj, cur);
                        }
                    }

                    botw::abi::call<void>(0x030bb7f8u, &fieldAt<u8>(list_obj, 0x8u));
                }
            }

            if (hit_detected) {
                sead::Vector3f actor_pos;
                copyVec3Bits(actor_pos, rawPtr(mActor), 0x204u);
                const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
                botw::GuestLocal<sead::Vector3f> delta;
                delta->x = static_cast<f32>(player_pos->x) - static_cast<f32>(actor_pos.x);
                delta->y = static_cast<f32>(player_pos->y) - static_cast<f32>(actor_pos.y);
                delta->z = static_cast<f32>(player_pos->z) - static_cast<f32>(actor_pos.z);

                const f32 distance = botw::abi::call<f32>(0x03c6fcf0u, delta.ptr());
                const f32 max_dist =
                    static_cast<f32>(fieldAt<be<f32>>(rawPtr(mPainTalkDistance_s), 0u));
                if (!(distance > max_dist)) {
                    aiChangeChildRaw(this, rodataStr<0x1010e294u>(""), nullptr);

                    botw::GuestLocal<LocalStorage<0x4cu>> msg_buf;
                    fieldAt<be<u32>>(msg_buf.ptr(), 0x0u) = guestAddrOf(msg_buf.ptr()) + 0xcu;
                    fieldAt<be<u32>>(msg_buf.ptr(), 0x4u) = 0x10263950u;
                    fieldAt<be<s32>>(msg_buf.ptr(), 0x8u) = 64;
                    botw::abi::call<void>(0x030b0fbcu, msg_buf.ptr());
                    const u32 str_raw = static_cast<u32>(fieldAt<be<u32>>(msg_buf.ptr(), 0x0u));
                    *ptrFromGuest<u8>(str_raw) = botw::global_at<u8, 0x10263a00u>();
                    fieldAt<be<u32>>(msg_buf.ptr(), 0x4u) = 0x1010df44u;

                    const u32 variant = randomU32(globalRandom(), 3u);
                    botw::abi::call<void>(0x030b0e10u, msg_buf.ptr(), rodataStr<0x1010e2c8u>(""),
                                          variant);
                    botw::abi::call<void>(0x02b56960u, &fieldAt<u8>(this, 0x58u), msg_buf.ptr(),
                                          eps);
                }
            }
        }
    }

    if (fieldAt<u8>(rawPtr(mIsAppearCheck_m), 0u) != 0u && fieldAt<u8>(this, 0x44u) == 0u) {
        botw::abi::call<void>(0x0383ec68u, rawPtr(mActor), 0x1au, 1u, 0u);
        if (fieldAt<u8>(rawPtr(mIsAppearCheck_m), 0u) != 0u && fieldAt<u8>(this, 0x44u) == 0u &&
            fieldAt<u8>(this, 0x45u) == 0u) {
            void* actor = rawPtr(mActor);
            const u32 slot_id = botw::abi::call<u32>(0x02c19610u);
            void* holder = botw::abi::call<void*>(
                0x034bcbbcu, rawPtr(fieldAt<gptr<void>>(actor, 0x3a0u)), slot_id);
            if (holder != nullptr) {
                botw::GuestLocal<sead::SafeString> bone_key(rodataStr<0x1010e27cu>(""));
                void* node = botw::abi::call<void*>(0x034a9a10u, holder, bone_key.ptr());
                if (node != nullptr && botw::abi::call<u32>(0x03485c18u, node) != 0u) {
                    botw::abi::call<void>(0x02c1a5fcu, rawPtr(mActor));
                    fieldAt<u8>(this, 0x45u) = 1u;
                }
            }
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    void* player_pos = botw::abi::call<void*>(0x02b62a40u);
    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1010e2a0u>(""));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x026ab1a8u;

    do {
        if (child->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = child->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = child->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> setter_copy(*setter);
                botw::abi::call<void>(0x026ab360u, sub, player_pos, target_key.ptr(),
                                      setter_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x026ab1a8u, &child->mParams, player_pos, target_key.ptr());
        if (child->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        child = child->vcallGetCurrentChild();
    } while (child != nullptr);

    botw::abi::call<void>(0x02b5698cu, &fieldAt<u8>(this, 0x58u));
}

void HiddenKorokRoot::loadParams_() {
    getStaticParam(&mPainTalkHitSpeed_s, "PainTalkHitSpeed");
    getStaticParam(&mPainTalkDistance_s, "PainTalkDistance");
    getMapUnitParam(&mKorokEventStartWaitFrame_m, "KorokEventStartWaitFrame");
    getMapUnitParam(&mIsAppearCheck_m, "IsAppearCheck");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
    getMapUnitParam(&mIsHiddenKorokLiftAppear_m, "IsHiddenKorokLiftAppear");
    getMapUnitParam(&mIsInvisibleKorok_m, "IsInvisibleKorok");
}

bool HiddenKorokRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) != 0x01800010u)
        return false;
    void* actor = rawPtr(mActor);
    if (void* sub = rawPtr(fieldAt<gptr<u8>>(actor, 0x404u)); sub != nullptr)
        fieldAt<u8>(sub, 0xaeu) = 0u;
    botw::abi::call<void>(0x0383ec68u, actor, 0x1au, 0u, 0u);
    botw::abi::call<void>(0x026a9158u, this);
    return true;
}

BOTW_EXPORT(0x026a9398, &HiddenKorokRoot::enter_);
BOTW_EXPORT(0x026a9c48, &HiddenKorokRoot::calc_);
BOTW_EXPORT(0x026ab4f4, &HiddenKorokRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026aa618, &HiddenKorokRoot::loadParams_);
BOTW_EXPORT(0x026aa72c, &HiddenKorokRoot::handleMessage_);

} // namespace uking::ai
