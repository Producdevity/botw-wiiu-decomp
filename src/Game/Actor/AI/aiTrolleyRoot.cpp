// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using TrolleyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x1016c330u>;
using TrolleyRailActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1016c300u>;

constexpr u32 kTrolleyOSGetCoreIdAddr = 0x04005070u;

f32 trolleyGetFrameDelta(s32 base_offset) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(kTrolleyOSGetCoreIdAddr);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    return detail::readField<f32>(detail::readPtr(world_mgr, offset), 0);
}

void trolleyNormalizeVec3(sead::Vector3f& vec, f32 min_sq) {
    const f32 x = vec.x;
    const f32 y = vec.y;
    const f32 z = vec.z;
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (!(sq_len > min_sq))
        return;
    const f32 inv = invSqrt(sq_len);
    vec.x = x * inv;
    vec.y = y * inv;
    vec.z = z * inv;
}

template <u32 SelfAddr>
void trolleySetDynamicParam(ksys::act::ai::ActionBase* child, void* value, const char* key_str,
                            u32 setter_fn) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = setter_fn;
    child->setDynamicParamImpl<SelfAddr>(value, key.ptr(), pmf.ptr());
}

struct TrolleyActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> bodyF4;
    BOTW_PAD(0xf8, 0x2a8);
    gptr<void> sub3a0;
    BOTW_PAD(0x3a4, 0x368);
    gptr<void> field70c;
};
BOTW_CHECK_OFFSET(TrolleyActorView, bodyF4, 0xf4);
BOTW_CHECK_OFFSET(TrolleyActorView, sub3a0, 0x3a0);
BOTW_CHECK_OFFSET(TrolleyActorView, field70c, 0x70c);

struct TrolleyConstraintArg {
    gptr<void> bodyA{};
    gptr<void> bodyB{};
    be<u32> field8{};
    be<u8> flagC{};
    be<u8> flagD{};
    u8 padE[2]{};
    be<f32> radius{};
    be<u8> flag14{};
    u8 pad15[3]{};
    std::array<be<u32>, 12> matA{};
    std::array<be<u32>, 12> matB{};
};
BOTW_CHECK_SIZE(TrolleyConstraintArg, 0x78);

} // namespace

TrolleyRoot* TrolleyRoot::construct(TrolleyRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<TrolleyRoot*>(detail::allocObject(0x9cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1016c454u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);

    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x2c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10463458u));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));

    detail::writeGuestPtr(self, 0x68, 0x1016c310u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x48));
    detail::writeField<u32>(self, 0x54, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x60, 0u);
    detail::writeField<u8>(self, 0x64, 0u);
    detail::writeGuestPtr(self, 0x68, 0x101acf38u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x6c));
    detail::writeField<u32>(self, 0x78, 0u);

    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x7c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    detail::writeField<u32>(self, 0x88, 0u);

    detail::writeGuestPtr(self, 0x8c, 0x1016c340u);
    detail::writeField<u32>(self, 0x90, detail::guestAddrOf(self));
    detail::writeField<u32>(self, 0x94, 0x0000ffffu);
    detail::writeField<u32>(self, 0x98, 0x029436e8u);
    detail::writeGuestPtr(self, 0x8c, 0x1016c358u);
    return self;
}

bool TrolleyRoot::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<TrolleyActorView*>(
        dynamicCast<TrolleyActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (!actor)
        return false;

    void* sub3a0 = rawPtr(actor->sub3a0);
    actor->field70c = &mSub8c;
    if (!sub3a0)
        return false;

    void* body = rawPtr(actor->bodyF4);
    if (!body)
        return false;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1016c374u>("Rail"));
    void* rail_body = botw::abi::call<void*>(0x034c3984u, sub3a0, key.ptr());
    if (!rail_body)
        return false;

    botw::GuestLocal<TrolleyConstraintArg> arg{};
    arg.ptr()->bodyA = body;
    arg.ptr()->bodyB = rail_body;
    arg.ptr()->field8 = 0u;
    arg.ptr()->flagC = 1u;
    arg.ptr()->flagD = 0u;
    arg.ptr()->radius = 10.0f;
    arg.ptr()->flag14 = 1u;
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    arg.ptr()->matA = ident;
    arg.ptr()->matB = ident;
    mConstraint = botw::abi::call<void*>(0x0345c924u, arg.ptr(), heap);
    return true;
}

bool TrolleyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0e4u, 0x1048e0e0u, 0x1016c2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c2d0u>>(type);
}

void TrolleyRoot::calc_() {
    const f32 kMaxNearDist = botw::global_at<be<f32>, 0x1016c3b4u>();
    if (detail::readField<u8>(this, 0x64) != 0u) {
        botw::abi::call<void>(0x0378dc60u, detail::addOffset(this, 0x3c),
                              detail::addOffset(this, 0x6c));
        detail::writeField<u8>(this, 0x64, 0u);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(this, 0x48));
        virtualCallThis<void>(this, 0x68u, 2u, detail::addOffset(this, 0x48));
    }

    botw::GuestLocal<sead::Vector3f> rail_pos{};
    detail::copyWords(rail_pos.ptr(), detail::globalPtr(0x10549dd0u), 3u);

    void* actor = rawPtr(mActor);
    void* body = detail::readPtr(actor, 0xf4);
    u32 dist_bits = detail::readGlobal<u32>(0x1016c388u);
    f32 dist = std::bit_cast<f32>(dist_bits);
    if (!body)
        return;

    const f32 kZero = botw::global_at<be<f32>, 0x1016c3a8u>();
    const f32 kMinSpeed = botw::global_at<be<f32>, 0x1016c398u>();
    const char* kChildA = rodataStr<0x1016c3d0u>("");
    const char* kChildB = rodataStr<0x1016c3e0u>("");
    const char* kChildC = rodataStr<0x1016c3ecu>("");

    const bool has_rail_link =
        botw::abi::call<s32>(0x03485be0u, body) != 0 &&
        botw::abi::call<s32>(0x0378da88u, detail::addOffset(this, 0x3c)) != 0;

    ksys::act::ai::ActionBase* child = nullptr;
    if (!has_rail_link) {
        child = vcallGetCurrentChild();
    } else {
        botw::GuestLocal<LocalStorage<0x0c>> rail_handle{};
        detail::writeField<u8>(rail_handle.ptr(), 0x0, 0u);
        detail::writeField<u32>(rail_handle.ptr(), 0x4, 0u);
        detail::writeField<u8>(rail_handle.ptr(), 0x8, 0u);

        const s32 link_id = detail::readField<s32>(this, 0x40);
        if (link_id == -1) {
            botw::abi::call<void>(0x031f9dc0u, rail_handle.ptr(), nullptr);
        } else {
            void* proc_mgr = detail::readPtr(this, 0x3c);
            void* lock = botw::abi::call<void*>(0x0378d87cu, proc_mgr);
            void* rail_actor = botw::abi::call<void*>(0x0378d8dcu, proc_mgr, link_id,
                                                      detail::readField<u8>(this, 0x44));
            if (rail_actor) {
                rail_actor = dynamicCast<TrolleyRailActorTypeNode>(rail_actor, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, rail_handle.ptr(), rail_actor);
            }
            if (lock) {
                botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, rail_handle.ptr(), nullptr);
            }
        }

        void* resolved_actor = botw::abi::call<void*>(0x030e1b88u, rail_handle.ptr());
        botw::GuestLocal<sead::Vector3f> actor_pos{};
        void* cur_actor = rawPtr(mActor);
        detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x224));

        botw::GuestLocal<sead::Vector3f> body_vel{};
        botw::abi::call<void>(0x03488aecu, body, body_vel.ptr());

        void* rail = nullptr;
        if (resolved_actor && botw::abi::call<void*>(0x0313834cu, resolved_actor) != nullptr) {
            void* rail_holder = botw::abi::call<void*>(0x0313834cu, resolved_actor);
            rail = detail::readPtr(rail_holder, 0x0);
        }

        if (rail) {
            const f32 dt_pos = trolleyGetFrameDelta(0xcc);
            botw::GuestLocal<sead::Vector3f> sample_pos{};
            sample_pos->x = static_cast<f32>(actor_pos->x) + static_cast<f32>(body_vel->x) * dt_pos;
            sample_pos->y = static_cast<f32>(actor_pos->y) + static_cast<f32>(body_vel->y) * dt_pos;
            sample_pos->z = static_cast<f32>(actor_pos->z) + static_cast<f32>(body_vel->z) * dt_pos;

            const f32 rail_param = botw::abi::call<f32>(0x02942174u, rail, sample_pos.ptr());
            if (!(kZero > rail_param)) {
                botw::GuestLocal<sead::Vector3f> rail_tan{};
                botw::abi::call<void>(0x0314dd84u, rail, rail_pos.ptr(), rail_tan.ptr(),
                                      rail_param);

                const f32 dt_turn = trolleyGetFrameDelta(0xc0);
                const f32 turn_base = botw::global_at<be<f32>, 0x1016c3b8u>();
                const f32 factor =
                    kMinSpeed - botw::abi::call<f32>(0x0421067cu, turn_base, dt_turn);

                auto* move_dir = reinterpret_cast<sead::Vector3f*>(mPad2c);
                const f32 dx = static_cast<f32>(rail_tan->x) - static_cast<f32>(move_dir->x);
                const f32 dy = static_cast<f32>(rail_tan->y) - static_cast<f32>(move_dir->y);
                const f32 dz = static_cast<f32>(rail_tan->z) - static_cast<f32>(move_dir->z);
                move_dir->x = static_cast<f32>(move_dir->x) + dx * factor;
                move_dir->y = static_cast<f32>(move_dir->y) + dy * factor;
                move_dir->z = static_cast<f32>(move_dir->z) + dz * factor;
                trolleyNormalizeVec3(*move_dir, kZero);

                botw::GuestLocal<sead::Vector3f> predicted_pos{};
                predicted_pos->x =
                    static_cast<f32>(actor_pos->x) + static_cast<f32>(body_vel->x) * dt_pos;
                predicted_pos->y =
                    static_cast<f32>(actor_pos->y) + static_cast<f32>(body_vel->y) * dt_pos;
                predicted_pos->z =
                    static_cast<f32>(actor_pos->z) + static_cast<f32>(body_vel->z) * dt_pos;

                dist = botw::abi::call<f32>(0x03c6fd44u, rail_pos.ptr(), predicted_pos.ptr());
                dist_bits = std::bit_cast<u32>(dist);
            }

            if (aiIsCurrentChildRaw(this, kChildA) &&
                botw::abi::call<s32>(0x0314dbe4u, rail) != 0) {
                const s32 num_pts = botw::abi::call<s32>(0x0314dae8u, rail);
                if (num_pts > 1) {
                    const void* pt_first = botw::abi::call<const void*>(0x0314dba0u, rail, 0);
                    bool near_end =
                        botw::abi::call<u32>(0x029424d0u, this, pt_first, body_vel.ptr()) != 0u;
                    if (!near_end) {
                        const void* pt_last =
                            botw::abi::call<const void*>(0x0314dba0u, rail, num_pts - 1);
                        near_end =
                            botw::abi::call<u32>(0x029424d0u, this, pt_last, body_vel.ptr()) != 0u;
                    }
                    if (near_end) {
                        const u32 rate_bits =
                            detail::readField<u32>(rawPtr(mNearGoalReduceRate_s), 0x0);
                        detail::writeField<u32>(this, 0x38, rate_bits);
                    }
                }
            }
        }

        botw::abi::call<void>(0x031f9d70u, rail_handle.ptr(), 2u);
        child = vcallGetCurrentChild();
    }

    const char* kKeyPos = rodataStr<0x1016c3c0u>("");
    const char* kKeyDir = rodataStr<0x1016c3c8u>("");
    const char* kKeyDist = rodataStr<0x1016c3f8u>("");
    const char* kKeySpeed = rodataStr<0x1016c404u>("");

    trolleySetDynamicParam<0x02944310u>(child, rail_pos.ptr(), kKeyPos, 0x0294400cu);
    trolleySetDynamicParam<0x02944310u>(child, detail::addOffset(this, 0x2c), kKeyDir, 0x0294400cu);

    botw::GuestLocal<be<u32>> dist_param(dist_bits);
    trolleySetDynamicParam<0x029441c4u>(child, dist_param.ptr(), kKeyDist, 0x02943fb8u);

    botw::GuestLocal<be<u32>> speed_param(detail::readField<u32>(this, 0x38));
    trolleySetDynamicParam<0x029441c4u>(child, speed_param.ptr(), kKeySpeed, 0x02943fb8u);

    botw::GuestLocal<ksys::act::ai::InlineParamPack> params{};
    botw::abi::call<void>(0x0420cbd8u, params.ptr(), ksys::act::ai::InlineParamPack::kNumParamsMax,
                          0x34u, 0x02944074u);
    detail::writeField<s32>(params.ptr(), 0x680, 0);
    {
        botw::GuestLocal<sead::SafeString> key(kKeyPos);
        params->addVec3(*rail_pos, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(kKeyDir);
        params->addVec3(*reinterpret_cast<sead::Vector3f*>(mPad2c), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(kKeyDist);
        params->addFloat(dist, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(kKeySpeed);
        params->addFloat(detail::readField<f32>(this, 0x38), *key, -1);
    }

    if (kZero <= dist && dist < kMaxNearDist) {
        const f32 dt = trolleyGetFrameDelta(0xc0);
        const f32 damping = botw::global_at<be<f32>, 0x10463450u>();
        auto* force = reinterpret_cast<sead::Vector3f*>(mPad2c + 0x50);

        const f32 orig_x = force->x;
        const f32 orig_y = force->y;
        const f32 orig_z = force->z;

        const f32 damped_x = orig_x * damping;
        const f32 damped_y = orig_y * damping;
        const f32 damped_z = orig_z * damping;
        force->x = damped_x;
        force->y = damped_y;
        force->z = damped_z;

        botw::GuestLocal<sead::Vector3f> step_force{};
        step_force->x = damped_x * dt;
        step_force->y = damped_y * dt;
        step_force->z = damped_z * dt;

        force->x = orig_x - static_cast<f32>(step_force->x);
        force->y = orig_y - static_cast<f32>(step_force->y);
        force->z = orig_z - static_cast<f32>(step_force->z);

        botw::GuestLocal<sead::Vector3f> side{};
        botw::abi::call<void>(0x03c6fc8cu, detail::globalPtr(0x10549de8u),
                              detail::addOffset(this, 0x2c), side.ptr());
        trolleyNormalizeVec3(*side, kZero);

        botw::GuestLocal<sead::Vector3f> ortho{};
        botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(this, 0x2c), side.ptr(), ortho.ptr());

        const auto* move_dir = reinterpret_cast<const sead::Vector3f*>(mPad2c);
        const f32 xy = static_cast<f32>(step_force->x) * static_cast<f32>(move_dir->x) +
                       static_cast<f32>(step_force->y) * static_cast<f32>(move_dir->y);
        const f32 proj = std::fmaf(step_force->z, move_dir->z, xy);
        const f32 dot_eps = botw::global_at<be<f32>, 0x1016c3bcu>();
        if (dot_eps < std::fabs(proj)) {
            const f32 accel = botw::global_at<be<f32>, 0x10463454u>();
            const f32 max_spd = botw::global_at<be<f32>, 0x10463458u>();
            const f32 next_spd = std::fmaf(accel, dt, detail::readField<f32>(this, 0x38));
            detail::writeField<f32>(this, 0x38, max_spd - next_spd >= 0.0f ? next_spd : max_spd);
        } else {
            botw::GuestLocal<sead::Vector3f> impulse{};
            impulse->x = static_cast<f32>(move_dir->x) * proj;
            impulse->y = static_cast<f32>(move_dir->y) * proj;
            impulse->z = static_cast<f32>(move_dir->z) * proj;
            botw::abi::call<void>(0x0348ca28u, body, impulse.ptr());
            detail::writeField<f32>(this, 0x38, kZero);
        }
    } else {
        botw::abi::call<void>(0x0348ca28u, body, detail::addOffset(this, 0x7c));
        detail::writeField<f32>(this, 0x7c, kZero);
        detail::writeField<f32>(this, 0x80, kZero);
        detail::writeField<f32>(this, 0x84, kZero);
    }

    if (detail::vcallAt<s32>(child, 0x0c, 0x2c) != 0 ||
        detail::vcallAt<s32>(child, 0x0c, 0x24) != 0) {
        if (aiIsCurrentChildRaw(this, kChildB) && detail::vcallAt<s32>(child, 0x0c, 0x2c) != 0) {
            aiChangeChildRaw(this, kChildA, params.ptr());
        } else {
            aiChangeChildRaw(this, kChildC, params.ptr());
        }
    } else if (detail::vcallAt<s32>(child, 0x0c, 0x34) != 0) {
        void* sub = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x404);
        if (sub && detail::vcallAt<s32>(sub, 0x00, 0x1c) != 0) {
            if (!aiIsCurrentChildRaw(this, kChildB)) {
                aiChangeChildRaw(this, kChildB, params.ptr());
            }
        } else if (kZero <= dist && dist < kMaxNearDist) {
            if (!aiIsCurrentChildRaw(this, kChildA)) {
                aiChangeChildRaw(this, kChildA, params.ptr());
            }
        } else {
            if (!aiIsCurrentChildRaw(this, kChildC)) {
                aiChangeChildRaw(this, kChildC, params.ptr());
            }
        }
    }

    if (body) {
        if (aiIsCurrentChildRaw(this, kChildA) || aiIsCurrentChildRaw(this, kChildB)) {
            if (botw::abi::call<f32>(0x0348e5c8u, body) > kZero) {
                botw::abi::call<void>(0x0348e540u, body, kZero);
            }
        } else if (aiIsCurrentChildRaw(this, kChildC)) {
            if (botw::abi::call<f32>(0x0348e5c8u, body) < kMinSpeed) {
                botw::abi::call<void>(0x0348e540u, body, kMinSpeed);
            }
        }
    }

    botw::abi::call<void>(0x0420cd64u, params.ptr(), ksys::act::ai::InlineParamPack::kNumParamsMax,
                          0x34u, 0x02944110u, 0u, 0u);
}

void TrolleyRoot::leave_() {}

void TrolleyRoot::loadParams_() {
    getStaticParam(&mNearGoalDist_s, "NearGoalDist");
    getStaticParam(&mNearGoalLimitSpd_s, "NearGoalLimitSpd");
    getStaticParam(&mNearGoalReduceRate_s, "NearGoalReduceRate");
}

BOTW_EXPORT(0x02941c70, &TrolleyRoot::construct);
BOTW_EXPORT(0x02941f78, &TrolleyRoot::init_);
BOTW_EXPORT(0x02942740, &TrolleyRoot::calc_);
BOTW_EXPORT(0x029444a8, &TrolleyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0294361c, &TrolleyRoot::leave_);
BOTW_EXPORT(0x02943620, &TrolleyRoot::loadParams_);

} // namespace uking::ai
