// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerSwim.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPlayerTraversal.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {
struct PlayerSwimSubView {
    be<u16> mFlags;
    BOTW_PAD(0x02, 0x0a);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(PlayerSwimSubView, mVtable, 0x0c);

struct PlayerSwimActorView {
    BOTW_PAD(0x0000, 0x083c);
    be<u32> mStateFlags;
    BOTW_PAD(0x0840, 0x15bc - 0x0840);
    u8 mRotationCtrl[0x04];
    BOTW_PAD(0x15c0, 0x1ac4 - 0x15c0);
    be<f32> mSwimDepth;
    BOTW_PAD(0x1ac8, 0x1e7c - 0x1ac8);
    PlayerSwimSubView mSubCtrl;
};
BOTW_CHECK_OFFSET(PlayerSwimActorView, mStateFlags, 0x083c);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mRotationCtrl, 0x15bc);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mSwimDepth, 0x1ac4);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mSubCtrl, 0x1e7c);

struct SwimRigidBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(SwimRigidBodyView, mFlags, 0xe8);

struct RawVec3 {
    be<u32> x;
    be<f32> y;
    be<u32> z;
};
BOTW_CHECK_SIZE(RawVec3, 0x0c);

bool isSwimAnimEqual(void* player, u32 target_addr) {
    botw::GuestLocal<sead::SafeString> target_name(sead::SafeString::fromGuestAddr(target_addr));
    void* cur_name = botw::abi::call<void*>(0x0370e458u, detail::readPtr(player, 0x394), 3u, 0u);
    detail::vcallAt<void>(cur_name, 0x04, 0x1c);
    detail::vcallAt<void>(cur_name, 0x04, 0x1c);
    const void* lhs = detail::readPtr(cur_name, 0x00);
    detail::vcallAt<void>(target_name.ptr(), 0x04, 0x1c);
    const void* rhs = detail::readPtr(target_name.ptr(), 0x00);
    if (lhs == rhs)
        return true;

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (s32 i = 0; i <= 0x80000; ++i) {
        const u8 ch_a = detail::readField<u8>(lhs, i);
        const u8 ch_b = detail::readField<u8>(rhs, i);
        if (ch_a != ch_b)
            return false;
        if (ch_a == nul)
            return true;
    }
    return false;
}

bool isSwimChild(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

bool isSwimTurnBlocked(void* player, u32 angle_mask) {
    botw::GuestLocal<be<u32>> target_yaw;
    botw::abi::call<void>(0x02d5a5d8u, player, target_yaw.ptr());
    const u32 diff =
        (detail::readField<u32>(player, 0x16a0) - static_cast<u32>(*target_yaw)) & angle_mask;
    botw::GuestLocal<be<u32>> diff_arg(diff);
    botw::GuestLocal<be<u32>> flag_arg(angle_mask & 0x20000000u);
    return botw::abi::call<u32>(0x02d69d4cu, player, diff_arg.ptr(), flag_arg.ptr()) == 0u;
}

void changeSwimChild(ksys::act::ai::Ai* self, u32 name_addr) {
    botw::abi::call<void>(0x02d2c6a0u, self, detail::globalPtr(name_addr), 0u);
}

} // namespace

bool PlayerSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490234u, 0x1049127cu, 0x101e1e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e1e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e1e08u>>(type);
}

bool PlayerSwim::init_(sead::Heap* heap) { return true; }

void PlayerSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* player = reinterpret_cast<PlayerSwimActorView*>(detail::ptrOf(mActor));
    player->mStateFlags = static_cast<u32>(player->mStateFlags) & ~0x2u;

    botw::abi::call<void>(0x02d85874u, player);
    botw::abi::call<void>(0x02d97c40u, player, 0u, 0u);

    if ((static_cast<u32>(player->mStateFlags) & 0x8u) != 0u)
        botw::abi::call<void>(0x02d976ecu, player);

    if ((static_cast<u16>(player->mSubCtrl.mFlags) & 0x4u) != 0u)
        detail::vcallAt<void>(&player->mSubCtrl, 0x0c, 0x6c, 2u);

    auto* rigid_body = botw::abi::call<SwimRigidBodyView*>(0x037966a8u, player);
    if (rigid_body != nullptr) {
        botw::GuestLocal<sead::Vector3f> offset;
        offset->x = 0.0f;
        offset->y = 1.4f;
        offset->z = 0.0f;
        botw::abi::call<void>(0x0344ec48u, rigid_body, &*offset);
    }

    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    botw::GuestLocal<be<u32>> yaw_bits;
    botw::abi::call<void>(0x02d5a5d8u, player, &*yaw_bits);
    botw::abi::call<void>(0x02650b90u, player->mRotationCtrl, 0u, static_cast<u32>(*yaw_bits), 0u);

    if (rigid_body != nullptr) {
        botw::GuestLocal<RawVec3> vel_in;
        botw::abi::call<void>(0x0344a890u, rigid_body, &*vel_in);

        botw::GuestLocal<RawVec3> vel_out;
        vel_out->x = vel_in->x;
        const f32 damped_y = static_cast<f32>(vel_in->y) * 0.5f;
        vel_out->y = (damped_y < -15.0f) ? -15.0f : damped_y;
        vel_out->z = vel_in->z;

        botw::abi::call<void>(0x0344ae90u, rigid_body, &*vel_out);
        botw::abi::call<void>(0x03448a5cu, rigid_body, 0u);
        rigid_body->mFlags = static_cast<u32>(rigid_body->mFlags) | 0x00022000u;
    }

    botw::abi::call<void>(0x02d75480u, player);
    const void* child_name = (static_cast<f32>(player->mSwimDepth) > 0.05f)
                                 ? detail::globalPtr(0x101e20a4u)
                                 : detail::globalPtr(0x101e20b4u);
    botw::abi::call<void>(0x02d2c6a0u, this, child_name, 0u);
    mSwimStateFlag = 0u;
}

bool PlayerSwim::tryGrabLadder() {
    void* player = rawPtr(mActor);
    const auto front = traversal::forward(player);
    const auto start = traversal::position(player, 0.5f);
    const f32 reach =
        botw::global_at<be<f32>, 0x101e5f94u>() + botw::global_at<be<f32>, 0x101e20c8u>();
    const auto end = traversal::offset(start, front, reach);
    traversal::Ray ray(11u);
    if (!traversal::findLadder(*this, ray, start, end))
        return false;
    const bool clear = botw::abi::call<u32>(0x02d81eecu, rawPtr(mActor)) != 0u;
    player = rawPtr(mActor);
    if (clear) {
        const f32 top = fieldAt<be<f32>>(player, 0x1b28u);
        const f32 height = botw::global_at<be<f32>, 0x101e5fa0u>();
        const f32 margin = botw::global_at<be<f32>, 0x101e216cu>();
        const f32 surface = botw::global_at<be<f32>, 0x101e5f9cu>();
        if (fieldAt<be<f32>>(player, 0x1afcu) < -std::fma(height, margin, -top) + surface) {
            changeSwimChild(this, 0x101e2170u);
            return true;
        }
    }
    fieldAt<u8>(player, 0x16e8u) = 1u;
    return false;
}

bool PlayerSwim::tryContextAction() {
    if (botw::abi::call<u32>(0x02d6b8f4u) == 0x0180000au) {
        actor::ActorAccess target;
        if (botw::abi::call<u32>(0x03172cc0u, traversal::actionManager(), target.ptr()) != 0u)
            fieldAt<be<s32>>(rawPtr(mActor), 0x16dcu) = 21;
    } else {
        botw::abi::call<void>(0x02d6b990u, rawPtr(mActor));
    }
    return traversal::tryContextAction<0x101e1e38u, true>(*this);
}

void PlayerSwim::calc_() {
    botw::abi::call<void>(0x02d85874u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    void* rigid_body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (rigid_body == nullptr)
        return;

    const f32 water_height = detail::readField<f32>(rigid_body, 0x1cc);
    if (static_cast<u8>(mDeepSwimFlag) == 0u) {
        const f32 enter_thresh =
            detail::readGlobal<f32>(0x101e5f9cu) + detail::readGlobal<f32>(0x101e20c8u);
        if (water_height > enter_thresh)
            mDeepSwimFlag = 1u;
    } else {
        const f32 exit_thresh =
            detail::readGlobal<f32>(0x101e5f9cu) + detail::readGlobal<f32>(0x101e2178u);
        if (water_height < exit_thresh) {
            if (!isSwimAnimEqual(detail::ptrOf(mActor), 0x101e21d0u)) {
                botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101e21d0u));
            }
            mDeepSwimFlag = 0u;
        }
    }

    if (isSwimAnimEqual(detail::ptrOf(mActor), 0x101e21d0u)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101e2188u));
        }
    }

    const f32 swim_depth_thresh = detail::readGlobal<f32>(0x101e2034u);
    const u32 angle_mask = detail::readGlobal<u32>(0x1031c9f4u);

    if (detail::readField<u8>(rigid_body, 0x158) == 1u) {
        if (!isSwimChild(this, 0x101e21e0u))
            changeSwimChild(this, 0x101e21e0u);
        void* player = detail::ptrOf(mActor);
        if (detail::readField<f32>(player, 0x1ac4) > swim_depth_thresh &&
            isSwimTurnBlocked(player, angle_mask)) {
            if (botw::abi::call<u32>(0x02d2c86cu, this) != 0u || tryGrabLadder()) {
                return;
            }
        }
        tryContextAction();
        mSwimStateFlag = 1u;
        return;
    }

    bool has_item_cond = false;
    if (detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x88c) != nullptr) {
        void* item_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x88c);
        if (botw::abi::call<u32>(0x02b71e28u, item_obj, 0u) != 0u)
            has_item_cond = true;
    }

    void* player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x8ec) >> 3) & 1u) != 0u) {
        const be<s32>* count_ptr = detail::vcallAt<const be<s32>*>(player, 0xe8, 0x2bc);
        const bool can_exit_water =
            (count_ptr != nullptr && static_cast<s32>(*count_ptr) >= 5) ||
            botw::abi::call<u32>(0x02d33ce4u, detail::ptrOf(mActor)) != 0u ||
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xb4c) != 0u ||
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xa74) != 0u;
        if (!can_exit_water || has_item_cond) {
            void* cur = detail::ptrOf(mActor);
            detail::writeField<u32>(cur, 0x850, detail::readField<u32>(cur, 0x850) | 2u);
            return;
        }
        if (botw::abi::call<u32>(0x02e17764u, 0u) == 0u) {
            void* cur = detail::ptrOf(mActor);
            detail::writeField<u32>(cur, 0x8e4, detail::readField<u32>(cur, 0x8e4) | 0x100u);
            botw::abi::call<void>(0x02ddfd30u, detail::ptrOf(mActor));
            cur = detail::ptrOf(mActor);
            detail::writeField<u32>(cur, 0x848, detail::readField<u32>(cur, 0x848) | 0x10u);
            return;
        }
    }

    if (isSwimChild(this, 0x101e21f0u) || isSwimChild(this, 0x101e2194u)) {
        if (botw::abi::call<u32>(0x02d2c86cu, this) != 0u || tryGrabLadder()) {
            return;
        }
    }

    ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(cur_child, 0x0c, 0x34) != 0u) {
        if (isSwimChild(this, 0x101e21e0u) || isSwimChild(this, 0x101e2204u)) {
            const u32 body_field = botw::abi::call<u32>(0x0344c5c4u, rigid_body);
            botw::GuestLocal<RawVec3> surface_pos;
            botw::abi::call<void>(0x03489980u, surface_pos.ptr(), body_field);
            player = detail::ptrOf(mActor);
            const f32 dy = std::fabs(static_cast<f32>(surface_pos->y) -
                                     detail::readField<f32>(player, 0x1afc));
            if (dy < detail::readGlobal<f32>(0x101e217cu)) {
                if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(player, 0x1298), 2u) != 0u) {
                    changeSwimChild(this, 0x101e21f0u);
                    return;
                }
                const u32 back_input = botw::abi::call<u32>(
                    0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298), 0x24u);
                player = detail::ptrOf(mActor);
                if (back_input != 0u && detail::readField<u8>(player, 0x1aa6) != 0u) {
                    changeSwimChild(this, 0x101e2194u);
                    return;
                }
            }
            if (detail::readField<f32>(player, 0x1ac4) > swim_depth_thresh &&
                isSwimTurnBlocked(player, angle_mask)) {
                if (botw::abi::call<u32>(0x02d2c86cu, this) != 0u || tryGrabLadder()) {
                    return;
                }
            }
        } else if (isSwimChild(this, 0x101e21f0u) || isSwimChild(this, 0x101e2194u)) {
            bool do_dash = false;
            if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                     2u) != 0u &&
                botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) == 0u) {
                do_dash = true;
            } else if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u) {
                do_dash = true;
            }
            if (do_dash) {
                changeSwimChild(this, 0x101e21f0u);
                return;
            }

            bool do_back = false;
            if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                     0x24u) != 0u &&
                botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) == 0u) {
                do_back = (detail::readField<u8>(detail::ptrOf(mActor), 0x1aa6) != 0u);
            } else if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u) {
                do_back = (detail::readField<u8>(detail::ptrOf(mActor), 0x1aa6) != 0u);
            }
            if (do_back) {
                changeSwimChild(this, 0x101e2194u);
                return;
            }
        } else if (isSwimChild(this, 0x101e2214u) &&
                   ((detail::readField<u32>(detail::ptrOf(mActor), 0x8dc) >> 1) & 1u) != 0u) {
            void* target_obj =
                detail::readPtr(detail::readPtr(detail::ptrOf(mActor), 0x1328), 0x74);
            if (target_obj != nullptr &&
                (botw::abi::call<u32>(0x0344a50cu, rigid_body) != 0u ||
                 botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) &&
                botw::abi::call<u32>(0x02d72d38u, detail::ptrOf(mActor)) != 0u) {
                player = detail::ptrOf(mActor);
                if (detail::readField<f32>(player, 0x1ac4) > swim_depth_thresh &&
                    isSwimTurnBlocked(player, angle_mask)) {
                    const u32 target_flags = detail::readField<u32>(target_obj, 0x1b8);
                    if ((target_flags & 0x10u) != 0u || (target_flags & 0x04u) != 0u)
                        changeSwimChild(this, 0x101e21acu);
                }
            }
            if (tryGrabLadder())
                return;
            if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
                changeSwimChild(this, 0x101e2180u);
                return;
            }
        }
    }

    ksys::act::ai::ActionBase* post_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(post_child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(post_child, 0x0c, 0x24) != 0u) {
        if (isSwimChild(this, 0x101e21e0u)) {
            if (((detail::readField<u32>(detail::ptrOf(mActor), 0x8ec) >> 5) & 1u) == 0u) {
                changeSwimChild(this, 0x101e2204u);
                tryContextAction();
                return;
            }
        } else if (isSwimChild(this, 0x101e2204u) || isSwimChild(this, 0x101e2228u) ||
                   isSwimChild(this, 0x101e223cu)) {
            changeSwimChild(this, 0x101e21e0u);
            tryContextAction();
            return;
        } else if (isSwimChild(this, 0x101e21f0u) || isSwimChild(this, 0x101e2194u)) {
            if (detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > swim_depth_thresh)
                changeSwimChild(this, 0x101e2204u);
            else
                changeSwimChild(this, 0x101e21e0u);
            return;
        } else if (isSwimChild(this, 0x101e2214u)) {
            if (detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > swim_depth_thresh)
                changeSwimChild(this, 0x101e2204u);
            else
                changeSwimChild(this, 0x101e21e0u);
            return;
        }
    }

    tryContextAction();
    mSwimStateFlag = 1u;
}

void PlayerSwim::leave_() {
    struct Matrix34Raw {
        be<f32> m[3][4];
    };

    auto* player = rawPtr(mActor);
    fieldAt<be<u32>>(player, 0x083cu) = static_cast<u32>(fieldAt<be<u32>>(player, 0x083cu)) & ~0x2u;
    fieldAt<be<u32>>(player, 0x0844u) =
        static_cast<u32>(fieldAt<be<u32>>(player, 0x0844u)) | 0x800u;
    fieldAt<be<f32>>(player, 0x18e0u) = 10.0f;
    fieldAt<be<f32>>(player, 0x18e4u) = 10.0f;
    fieldAt<be<f32>>(player, 0x18e8u) = -1.0f;
    fieldAt<be<f32>>(player, 0x19c8u) = 0.0f;

    if (virtualCall<bool>(player, 0xe8u, 187u)) {
        const u64 handle =
            botw::abi::call<u64>(0x031abb78u, player, rodataStr<0x101e2258u>("ReactionWater_Out"));
        const u32 obj_raw = static_cast<u32>(handle >> 32);
        const u32 id = static_cast<u32>(handle);
        const f32 px = static_cast<f32>(fieldAt<be<f32>>(player, 0x1238u));
        const f32 py = static_cast<f32>(fieldAt<be<f32>>(player, 0x1afcu));
        const f32 pz = static_cast<f32>(fieldAt<be<f32>>(player, 0x1240u));
#if BOTW_GUEST_LAYOUT
        void* effect = obj_raw ? botw::guest_to_host<void>(obj_raw) : nullptr;
#else
        void* effect = reinterpret_cast<void*>(static_cast<uintptr_t>(obj_raw));
#endif
        if (effect && static_cast<u32>(fieldAt<be<u32>>(effect, 0x0cu)) == id) {
            fieldAt<be<f32>>(effect, 0x64u) = px;
            fieldAt<be<f32>>(effect, 0x68u) = py;
            fieldAt<be<f32>>(effect, 0x6cu) = pz;
            fieldAt<be<f32>>(effect, 0x70u) = 1.0f;
            fieldAt<be<f32>>(effect, 0x74u) = 1.0f;
            fieldAt<be<f32>>(effect, 0x78u) = 1.0f;
            fieldAt<be<u32>>(effect, 0x138u) =
                static_cast<u32>(fieldAt<be<u32>>(effect, 0x138u)) | 4u;
        }
    }

    auto* player_bytes = reinterpret_cast<u8*>(player);
    botw::abi::call<void>(0x02650b90u, player_bytes + 0x1598u, 0u, 0u, 0u);

    const auto& offset = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    f32 src[3][4];
    for (s32 r = 0; r < 3; ++r) {
        src[r][0] = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x1598u, r * 12u + 0u));
        src[r][1] = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x1598u, r * 12u + 4u));
        src[r][2] = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x1598u, r * 12u + 8u));
    }
    src[0][3] = static_cast<f32>(offset.x);
    src[1][3] = static_cast<f32>(offset.y);
    src[2][3] = static_cast<f32>(offset.z);

    botw::GuestLocal<Matrix34Raw> out_mtx;
    for (s32 r = 0; r < 3; ++r) {
        const f32 b0 = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x15bcu, r * 12u + 0u));
        const f32 b1 = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x15bcu, r * 12u + 4u));
        const f32 b2 = static_cast<f32>(fieldAt<be<f32>>(player_bytes + 0x15bcu, r * 12u + 8u));
        for (s32 c = 0; c < 4; ++c) {
            const f32 t0 = static_cast<f32>(static_cast<f64>(src[0][c]) * static_cast<f64>(b0));
            const f32 t1 = static_cast<f32>(
                std::fma(static_cast<f64>(src[1][c]), static_cast<f64>(b1), static_cast<f64>(t0)));
            const f32 t2 = static_cast<f32>(
                std::fma(static_cast<f64>(src[2][c]), static_cast<f64>(b2), static_cast<f64>(t1)));
            out_mtx->m[r][c] = t2;
        }
    }

    botw::abi::call<void>(0x03c6fe5cu, out_mtx.ptr(), player_bytes + 0x1568u);

    fieldAt<be<f32>>(player, 0x1ae8u) = 0.0f;
    fieldAt<be<f32>>(player, 0x1ae4u) = 0.0f;
    fieldAt<be<f32>>(player, 0x18d4u) = 0.0f;
    fieldAt<be<f32>>(player, 0x18d8u) = 0.0f;
    fieldAt<be<f32>>(player, 0x18dcu) = 1.0f;

    if (auto* rigid_body = botw::abi::call<SwimRigidBodyView*>(0x037966a8u, player)) {
        rigid_body->mFlags = static_cast<u32>(rigid_body->mFlags) & ~0x00022000u;
    }
    botw::abi::call<void>(0x02d754ecu, player);
}

void PlayerSwim::loadParams_() {
    getStaticParam(&mCatchHeightL_s, "CatchHeightL");
    getStaticParam(&mCatchHeightH_s, "CatchHeightH");
    getStaticParam(&mEnableHeight_s, "EnableHeight");
}

BOTW_EXPORT(0x02d2f7d8, &PlayerSwim::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d2f894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d2f8e8, &PlayerSwim::init_);
BOTW_EXPORT(0x02d2c6a4, &PlayerSwim::enter_);
BOTW_EXPORT(0x02d2d774, &PlayerSwim::tryGrabLadder);
BOTW_EXPORT(0x02d2dbec, &PlayerSwim::tryContextAction);
BOTW_EXPORT(0x02d2de5c, &PlayerSwim::calc_);
BOTW_EXPORT(0x02d2e9fc, &PlayerSwim::leave_);
BOTW_EXPORT(0x02d2ecb0, &PlayerSwim::loadParams_);

} // namespace uking::ai
