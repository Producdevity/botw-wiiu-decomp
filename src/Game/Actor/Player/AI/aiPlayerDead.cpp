// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerDead.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901fcu, 0x104911a4u, 0x101dee98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dee88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dee78u>>(type);
}

namespace {

#if BOTW_GUEST_LAYOUT
void updateDeadFallSpeed(ksys::act::ai::Ai* self, u32 c_zero_bits) {
    void* const actor = rawPtr(self->mActor);
    fieldAt<be<u32>>(actor, 0x1ae4u) = c_zero_bits;
    fieldAt<be<u32>>(actor, 0x1ae8u) = c_zero_bits;
    if (void* const sub = botw::abi::call<void*>(0x037966a8u, actor)) {
        botw::abi::call<void>(0x0344ae90u, sub, ptrFromGuest<const void>(0x10549dd0u));
    }
}

void finishEnterAfterDamageCheck(ksys::act::ai::Ai* self, void* initial_actor, u32 c_zero_bits,
                                 f32 c_zero_f, f32 c_blend_time) {
    void* const actor_a = rawPtr(self->mActor);
    botw::abi::call<void>(0x03713060u, rawPtr(fieldAt<gptr<void>>(actor_a, 0x394u)), 10u, 0u,
                          static_cast<f32>(fieldAt<be<f32>>(actor_a, 0x1ae4u)));
    const char* const next_child = ptrFromGuest<const char>(0x101df1c0u);
    const void* const zero_vec = ptrFromGuest<const void>(0x10549dd0u);

    if (botw::abi::call<u32>(0x0378af4cu, rawPtr(self->mActor)) != 0u) {
        virtualCall<void>(rawPtr(self->mActor), 0xe8u, (0x724u - 0x0cu) / 8u, 0u);
        void* const actor_b = rawPtr(self->mActor);
        fieldAt<be<u32>>(actor_b, 0x1ae8u) = c_zero_bits;
        fieldAt<be<u32>>(actor_b, 0x1ae4u) = c_zero_bits;
        if (void* const sub = botw::abi::call<void*>(0x037966a8u, actor_b)) {
            botw::abi::call<void>(0x0344ae90u, sub, zero_vec);
        }
        aiChangeChildRaw(self, next_child, nullptr);
        return;
    }

    auto getActionType = [&]() -> s32 {
        void* const obj = botw::abi::call<void*>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(initial_actor, 0xe8u) + 0x3fcu),
            initial_actor);
        return botw::abi::call<s32>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(obj, 0x1cu) + 0x44u), obj);
    };
    auto callActorVt58c = [](void* actor) -> u32 {
        return botw::abi::call<u32>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(actor, 0xe8u) + 0x58cu), actor);
    };
    auto callActorVt83c = [](void* actor) -> void* {
        return botw::abi::call<void*>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(actor, 0xe8u) + 0x83cu), actor);
    };
    auto callActorVt414 = [](void* actor) -> void* {
        return botw::abi::call<void*>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(actor, 0xe8u) + 0x414u), actor);
    };

    bool check_58c = false;
    if (botw::abi::call<u32>(0x02d82148u, rawPtr(self->mActor)) != 0u) {
        if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(self->mActor), 0x8e4u)) >> 1u) & 1u) != 0u) {
            check_58c = (callActorVt58c(rawPtr(self->mActor)) != 0u);
        } else {
            const s32 action_type = getActionType();
            if (botw::abi::call<u32>(0x02b7270cu, action_type) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, rawPtr(self->mActor),
                                      ptrFromGuest<const char>(0x101df1b4u), 1u, c_blend_time);
                void* const a = rawPtr(self->mActor);
                const u32 rumble_type = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0u));
                const f32 rumble_power = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0u));
                const f32 rumble_scale = botw::global_at<be<f32>, 0x101df0d8u>();
                botw::abi::call<void>(0x02b7a5bcu, rumble_type, static_cast<u8*>(a) + 0x1238u, 2u,
                                      0u, ptrFromGuest<const void>(0x10549de8u), 1u, rumble_power,
                                      rumble_scale);
                botw::GuestLocal<be<u32>> msg_a(19u);
                botw::GuestLocal<be<u32>> msg_b(3u);
                void* const mgr = rawPtr(fieldAt<gptr<void>>(rawPtr(self->mActor), 0x398u));
                botw::abi::call<void>(0x0382ede4u, rawPtr(fieldAt<gptr<void>>(mgr, 0x70u)),
                                      msg_a.ptr(), msg_b.ptr(), 2u);
                aiChangeChildRaw(self, next_child, nullptr);
                return;
            }
            if (botw::abi::call<u32>(0x02d7e39cu, rawPtr(self->mActor)) != 0u) {
                if (botw::abi::call<u32>(0x02da1f18u, rawPtr(self->mActor)) != 0u) {
                    void* const a = rawPtr(self->mActor);
                    fieldAt<be<u32>>(a, 0x840u) =
                        static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
                    botw::abi::call<void>(0x02d4ad40u, rawPtr(self->mActor),
                                          ptrFromGuest<const char>(0x101df174u), 1u, c_blend_time);
                    void* const sub_obj = callActorVt83c(rawPtr(self->mActor));
                    botw::abi::call<void>(0x0335d224u, sub_obj, zero_vec, zero_vec, 0u);
                } else {
                    botw::abi::call<void>(0x02d4ad40u, rawPtr(self->mActor),
                                          ptrFromGuest<const char>(0x101df100u), 1u, c_blend_time);
                }
                aiChangeChildRaw(self, next_child, nullptr);
                return;
            }
            updateDeadFallSpeed(self, c_zero_bits);
            aiChangeChildRaw(self, next_child, nullptr);
            return;
        }
    } else {
        check_58c = (callActorVt58c(rawPtr(self->mActor)) != 0u);
    }

    if (check_58c) {
        void* const a_snd = rawPtr(self->mActor);
        botw::abi::call<void>(0x03713060u, rawPtr(fieldAt<gptr<void>>(a_snd, 0x394u)), 11u, 0u,
                              static_cast<f32>(botw::global_at<be<f32>, 0x101df0dcu>()));
        void* const a_vel = rawPtr(self->mActor);
        f32 vx = static_cast<f32>(fieldAt<be<f32>>(a_vel, 0x1568u));
        f32 vy = static_cast<f32>(fieldAt<be<f32>>(a_vel, 0x1578u));
        f32 vz = static_cast<f32>(fieldAt<be<f32>>(a_vel, 0x1588u));
        const f32 sq_len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
        const f32 c_half = static_cast<f32>(botw::global_at<be<f32>, 0x101df0e0u>());
        if (sq_len > c_zero_f) {
            const f32 c_three = static_cast<f32>(botw::global_at<be<f32>, 0x101df0e4u>());
            const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq_len));
            const f32 est_sq = static_cast<f32>(est * est);
            const f32 half_est = static_cast<f32>(est * static_cast<f64>(c_half));
            const f32 inv = -std::fmaf(est_sq, sq_len, -c_three) * half_est;
            vx *= inv;
            vy *= inv;
            vz *= inv;
        }

        void* const a_pos = rawPtr(self->mActor);
        botw::GuestLocal<sead::Vector3f> start_pos;
        start_pos->x = static_cast<f32>(fieldAt<be<f32>>(a_pos, 0x1238u)) - vx * c_half;
        start_pos->y = static_cast<f32>(fieldAt<be<f32>>(a_pos, 0x123cu)) - vy * c_half;
        start_pos->z = static_cast<f32>(fieldAt<be<f32>>(a_pos, 0x1240u)) - vz * c_half;

        const f32 c_ext = static_cast<f32>(botw::global_at<be<f32>, 0x101df0e8u>());
        botw::GuestLocal<sead::Vector3f> end_pos;
        end_pos->x = static_cast<f32>(start_pos->x) - vx * c_ext;
        end_pos->y = static_cast<f32>(start_pos->y) - vy * c_ext;
        end_pos->z = static_cast<f32>(start_pos->z) - vz;

        void* const handle_slot = callActorVt414(rawPtr(self->mActor));
        void* target = nullptr;
        if (botw::abi::call<u32>(0x0378dbbcu, static_cast<u8*>(handle_slot) + 8u,
                                 static_cast<u32>(fieldAt<be<u32>>(handle_slot, 0u))) == 0u) {
            void* const cand =
                botw::abi::call<void*>(0x0378de50u, static_cast<u8*>(handle_slot) + 8u, 0u,
                                       static_cast<u32>(fieldAt<be<u32>>(handle_slot, 0u)));
            if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101deea8u;
            }
            if (cand != nullptr &&
                botw::abi::call<u32>(
                    *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(cand, 0xe8u) + 0x0cu),
                    cand, ptrFromGuest<const void>(0x10485cdcu)) != 0u) {
                target = cand;
            }
        }

        void* const hit_arg = botw::abi::call<void*>(0x02b6768cu, target, 0u);
        botw::GuestLocal<be<u32>> mask(15u);
        if (botw::abi::call<u32>(0x02d81938u, rawPtr(self->mActor), start_pos.ptr(), end_pos.ptr(),
                                 mask.ptr(), hit_arg, 0u, 0u, c_half) == 0u) {
            void* const a_hit = rawPtr(self->mActor);
            botw::abi::call<void>(0x03713060u, rawPtr(fieldAt<gptr<void>>(a_hit, 0x394u)), 11u, 0u,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x101df0ecu>()));
        }

        botw::abi::call<void>(0x02d46ff4u, reinterpret_cast<u8*>(rawPtr(self->mActor)) + 0x1f74u);
        botw::abi::call<void>(0x02d4ad40u, rawPtr(self->mActor),
                              ptrFromGuest<const char>(0x101df15cu), 1u, c_blend_time);
    }

    aiChangeChildRaw(self, next_child, nullptr);
}
#endif

} // namespace

bool PlayerDead::init_(sead::Heap* heap) { return true; }

void PlayerDead::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    if (void* const global_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637acu>())) {
        botw::abi::call<void>(0x02a2fe38u, global_mgr);
    }
    botw::abi::call<void>(0x02d91438u, rawPtr(mActor), 0u);

    if (botw::global_at<u8, 0x10463ec4u>() == 0u && botw::global_at<u8, 0x10463ed1u>() == 0u) {
        void* const actor = rawPtr(mActor);
        botw::GuestLocal<sead::Vector3f> pos_copy;
        std::memcpy(&pos_copy->x, static_cast<const u8*>(actor) + 0x1238u, 4u);
        std::memcpy(&pos_copy->y, static_cast<const u8*>(actor) + 0x123cu, 4u);
        std::memcpy(&pos_copy->z, static_cast<const u8*>(actor) + 0x1240u, 4u);
        botw::abi::call<void>(0x02dbd628u, rawPtr(botw::global_at<gptr<void>, 0x10464050u>()),
                              pos_copy.ptr());
    }

    botw::abi::call<void>(0x02ddfcbcu, rawPtr(mActor));
    void* const actor_flags = rawPtr(mActor);
    fieldAt<be<u32>>(actor_flags, 0x364u) =
        static_cast<u32>(fieldAt<be<u32>>(actor_flags, 0x364u)) | 0x10u;
    void* const actor_bits = rawPtr(mActor);
    fieldAt<be<u32>>(actor_bits, 0x840u) =
        static_cast<u32>(fieldAt<be<u32>>(actor_bits, 0x840u)) & 0xbfffffffu;

    void* const initial_actor = rawPtr(mActor);
    const u32 has_prev = botw::abi::call<u32>(0x037b7cacu, this);
    const u32 c_zero_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101df0ccu>());
    const f32 c_zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x101df0ccu>());
    const f32 c_blend_time = static_cast<f32>(botw::global_at<be<f32>, 0x101df0d0u>());

    if (has_prev != 0u) {
        botw::abi::call<void>(0x037b7e9cu, this,
                              static_cast<u32>(static_cast<u16>(fieldAt<be<u16>>(this, 0x14u))),
                              0u);
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    if (static_cast<s32>(fieldAt<be<s32>>(initial_actor, 0x16d0u)) == 1) {
        void* const a = rawPtr(mActor);
        fieldAt<be<u32>>(a, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    auto callVtOnActor = [](void* actor, u32 slot_off) -> u32 {
        return botw::abi::call<u32>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(actor, 0xe8u) + slot_off), actor);
    };
    auto getActionType = [&]() -> s32 {
        void* const obj = botw::abi::call<void*>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(initial_actor, 0xe8u) + 0x3fcu),
            initial_actor);
        return botw::abi::call<s32>(
            *botw::guest_to_host<const be<u32>>(fieldAt<be<u32>>(obj, 0x1cu) + 0x44u), obj);
    };

    if (callVtOnActor(initial_actor, 0x5e4u) != 0u) {
        void* const a = rawPtr(mActor);
        fieldAt<be<u32>>(a, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
        botw::abi::call<void>(0x02d4ad40u, rawPtr(mActor), ptrFromGuest<const char>(0x101df168u),
                              1u, c_blend_time);
        updateDeadFallSpeed(this, c_zero_bits);
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    if (((static_cast<u32>(fieldAt<be<u32>>(initial_actor, 0x8dcu)) >> 19u) & 1u) != 0u) {
        void* const a = rawPtr(mActor);
        fieldAt<be<u32>>(a, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
        botw::GuestLocal<sead::SafeString> target_as(sead::SafeString::fromGuestAddr(0x101df174u));
        auto* const cur_as = botw::abi::call<sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 0u, 0u);
        cur_as->callAssureTermination();
        cur_as->callAssureTermination();
        target_as->callAssureTermination();
        const char* const cur_str = cur_as->cstr();
        const char* const dst_str = target_as->cstr();
        bool eq = (cur_str == dst_str);
        if (!eq) {
            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 c1 = static_cast<u8>(cur_str[i]);
                const u8 c2 = static_cast<u8>(dst_str[i]);
                if (c1 != c2)
                    break;
                if (c1 == nul) {
                    eq = true;
                    break;
                }
            }
        }
        if (!eq) {
            botw::abi::call<void>(0x02d4ad40u, rawPtr(mActor),
                                  ptrFromGuest<const char>(0x101df174u), 1u, c_blend_time);
        }
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    if (((static_cast<u32>(static_cast<u16>(fieldAt<be<u16>>(initial_actor, 0x1e7cu))) >> 3u) &
         1u) != 0u) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df0f8u), nullptr);
        return;
    }

    if (((static_cast<u32>(static_cast<u16>(fieldAt<be<u16>>(initial_actor, 0x1e7cu))) >> 4u) &
         1u) != 0u) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df138u), nullptr);
        return;
    }

    if (((static_cast<u32>(fieldAt<be<u32>>(initial_actor, 0x8e4u)) >> 3u) & 1u) != 0u) {
        botw::GuestLocal<LocalStorage<0x690u>> pack_buf;
        botw::abi::call<void>(0x0420cbd8u, pack_buf.ptr(), 0x20u, 0x34u, 0x02d0530cu);
        fieldAt<be<u32>>(pack_buf.ptr(), 0x680u) = 0u;
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101df0f0u));
        botw::abi::call<void>(0x030ec7dcu, pack_buf.ptr(), ptrFromGuest<const void>(0x10549dd0u),
                              key.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x02d03874u, this, ptrFromGuest<const char>(0x101df184u),
                              pack_buf.ptr());
        botw::abi::call<void>(0x0420cd64u, pack_buf.ptr(), 0x20u, 0x34u, 0x02d053a8u, 0u, 0u);
        return;
    }

    if (getActionType() == 0x21) {
        void* const a = rawPtr(mActor);
        fieldAt<be<u32>>(a, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
        if (botw::abi::call<u32>(0x02d82148u, rawPtr(mActor)) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, rawPtr(mActor),
                                  ptrFromGuest<const char>(0x101df100u), 1u, c_blend_time);
        }
        void* const a_spd = rawPtr(mActor);
        fieldAt<be<u32>>(a_spd, 0x1ae4u) = c_zero_bits;
        fieldAt<be<u32>>(a_spd, 0x1ae8u) = c_zero_bits;
        if (void* const sub = botw::abi::call<void*>(0x037966a8u, a_spd)) {
            fieldAt<be<u32>>(sub, 0xe8u) =
                static_cast<u32>(fieldAt<be<u32>>(sub, 0xe8u)) & 0xfffffff7u;
            botw::abi::call<void>(0x0344ae90u, sub, ptrFromGuest<const void>(0x10549dd0u));
        }
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    if (getActionType() == 0x1b) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df144u), nullptr);
        return;
    }

    if (getActionType() == 0x18) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df194u), nullptr);
        return;
    }

    if (getActionType() == 0x15 || getActionType() == 0x14 || getActionType() == 0x17 ||
        getActionType() == 0x16 || getActionType() == 0x1e || getActionType() == 0x1f ||
        getActionType() == 0x0a) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df108u), nullptr);
        return;
    }

    if (callVtOnActor(rawPtr(mActor), 0x58cu) != 0u) {
        if (botw::abi::call<u32>(0x02d33884u, rawPtr(mActor)) != 0u) {
            void* const sub = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
            if (sub != nullptr &&
                botw::abi::call<u32>(0x0330c764u,
                                     rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u))) == 0u &&
                botw::abi::call<u32>(0x03449cb8u, sub) == 0u) {
                void* const obj =
                    botw::abi::call<void*>(*botw::guest_to_host<const be<u32>>(
                                               fieldAt<be<u32>>(rawPtr(mActor), 0xe8u) + 0x83cu),
                                           rawPtr(mActor));
                if (botw::abi::call<u32>(0x03485c18u, rawPtr(fieldAt<gptr<void>>(obj, 0x18u))) !=
                    0u) {
                    void* const a = rawPtr(mActor);
                    fieldAt<be<u32>>(a, 0x848u) =
                        static_cast<u32>(fieldAt<be<u32>>(a, 0x848u)) | 0x40000u;
                }
            }
            aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df108u), nullptr);
            return;
        }
        finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
        return;
    }

    if (getActionType() == 0x11) {
        if (botw::abi::call<u32>(0x02d82148u, rawPtr(mActor)) != 0u) {
            aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df118u), nullptr);
            return;
        }
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df108u), nullptr);
        return;
    }

    if (getActionType() == 0x0f) {
        if (botw::abi::call<u32>(0x02d82148u, rawPtr(mActor)) != 0u) {
            aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df128u), nullptr);
            return;
        }
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x101df108u), nullptr);
        return;
    }

    void* const act = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> pos_hi;
    botw::GuestLocal<sead::Vector3f> pos_lo;
    std::memcpy(&pos_hi->x, static_cast<const u8*>(act) + 0x1238u, 4u);
    pos_hi->y = static_cast<f32>(fieldAt<be<f32>>(act, 0x123cu)) +
                static_cast<f32>(botw::global_at<be<f32>, 0x101e5f90u>());
    std::memcpy(&pos_hi->z, static_cast<const u8*>(act) + 0x1240u, 4u);

    std::memcpy(&pos_lo->x, static_cast<const u8*>(act) + 0x1238u, 4u);
    pos_lo->y = static_cast<f32>(fieldAt<be<f32>>(act, 0x123cu)) -
                static_cast<f32>(botw::global_at<be<f32>, 0x101df0d4u>());
    std::memcpy(&pos_lo->z, static_cast<const u8*>(act) + 0x1240u, 4u);

    if (botw::abi::call<u32>(0x02d85374u, act, pos_hi.ptr(), pos_lo.ptr(), 0u, 0u) == 0u) {
        void* const a = rawPtr(mActor);
        fieldAt<be<u32>>(a, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(a, 0x840u)) | 0x40000000u;
    }

    finishEnterAfterDamageCheck(this, initial_actor, c_zero_bits, c_zero_f, c_blend_time);
#endif
}

void PlayerDead::calc_() {
    botw::GuestLocal<sead::SafeString> dead_key(sead::SafeString::fromGuestAddr(0x101df1dcu));
    if (botw::abi::call<u32>(0x037b82e8u, this, dead_key.ptr()) != 0u) {
        botw::GuestLocal<sead::SafeString> empty_key(sead::SafeString::fromGuestAddr(0x101df1d4u));
        void* actor = rawPtr(mActor);
        auto* as_name = botw::abi::call<sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<void>>(actor, 0x394u)), 0u, 0u);
        as_name->callAssureTermination();
        as_name->callAssureTermination();
        empty_key->callAssureTermination();

        const char* cur_str = as_name->cstr();
        const char* target_str = empty_key->cstr();
        bool is_equal = (cur_str == target_str);
        if (!is_equal) {
            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 c1 = static_cast<u8>(cur_str[i]);
                const u8 c2 = static_cast<u8>(target_str[i]);
                if (c1 != c2)
                    break;
                if (c1 == nul) {
                    is_equal = true;
                    break;
                }
            }
        }
        if (is_equal) {
            botw::abi::call<void>(0x02d7a7d4u, rawPtr(mActor));
            botw::abi::call<void>(0x02d6b514u, rawPtr(mActor));
        }
    }
    botw::abi::call<void>(0x037b84ecu, this);
}

void PlayerDead::loadParams_() {
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePower_s, "RumblePower");
}

BOTW_EXPORT(0x02d03878, &PlayerDead::enter_);
BOTW_EXPORT(0x02d054e0, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d0559c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d055f0, &PlayerDead::init_);
BOTW_EXPORT(0x02d04760, &PlayerDead::calc_);
BOTW_EXPORT(0x02d048ec, &PlayerDead::loadParams_);

} // namespace uking::ai
