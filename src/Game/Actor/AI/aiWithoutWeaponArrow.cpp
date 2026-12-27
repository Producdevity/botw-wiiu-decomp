// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWithoutWeaponArrow.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr uking::actor::RuntimeType kArrowBaseActorType{0x10485cd8u, 0x10485cdcu, 0x101732c0u};

constexpr u32 kKeyHold = 0x10173324u;
constexpr u32 kKeyShoot = 0x1017332cu;
constexpr u32 kKeyFade = 0x10173334u;
constexpr u32 kKeyExplode = 0x1017333cu;
constexpr u32 kKeyStick = 0x10173344u;
constexpr u32 kKeyAtkEnemyBody = 0x10173350u;
constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr f32 kStickEps = 1.1920928955078125e-07f;

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

void copyRawVec3(void* dst, s32 dst_off, const void* src, s32 x_off, s32 y_off, s32 z_off) {
    detail::writeField<u32>(dst, dst_off + 0x00, detail::readField<u32>(src, x_off));
    detail::writeField<u32>(dst, dst_off + 0x04, detail::readField<u32>(src, y_off));
    detail::writeField<u32>(dst, dst_off + 0x08, detail::readField<u32>(src, z_off));
}

void negateRawVec3(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x00, detail::readField<u32>(src, 0x00) ^ 0x80000000u);
    detail::writeField<u32>(dst, 0x04, detail::readField<u32>(src, 0x04) ^ 0x80000000u);
    detail::writeField<u32>(dst, 0x08, detail::readField<u32>(src, 0x08) ^ 0x80000000u);
}

f32 invSqrtEst(f32 value) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 est_half = static_cast<f32>(est * 0.5);
    return std::fmaf(-est_sq, value, 3.0f) * est_half;
}

struct ReflectInfo {
    sead::Vector3f mDir;
    be<s32> mAtAttr;
};

} // namespace

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101732c0u>;

struct ArrowSub390View {
    BOTW_PAD(0x0, 0xac);
    be<s32> mModeAc;
};
BOTW_CHECK_OFFSET(ArrowSub390View, mModeAc, 0xac);

struct ArrowActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> mRigidBodyF4;
    BOTW_PAD(0xf8, 0x10c);
    be<f32> x;
    BOTW_PAD(0x208, 0x0c);
    be<f32> y;
    BOTW_PAD(0x218, 0x0c);
    be<f32> z;
    BOTW_PAD(0x228, 0x34);
    u8 mDir25c[0x0c];
    BOTW_PAD(0x268, 0x128);
    gptr<ArrowSub390View> mSub390;
};
BOTW_CHECK_OFFSET(ArrowActorView, mRigidBodyF4, 0xf4);
BOTW_CHECK_OFFSET(ArrowActorView, x, 0x204);
BOTW_CHECK_OFFSET(ArrowActorView, y, 0x214);
BOTW_CHECK_OFFSET(ArrowActorView, z, 0x224);
BOTW_CHECK_OFFSET(ArrowActorView, mDir25c, 0x25c);
BOTW_CHECK_OFFSET(ArrowActorView, mSub390, 0x390);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void WithoutWeaponArrow::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mStickTime_s, "StickTime");
    getStaticParam(&mAccel_s, "Accel");
    getStaticParam(&mAimSpeed_s, "AimSpeed");
    getStaticParam(&mFallAccel_s, "FallAccel");
    getStaticParam(&mFallAimSpeed_s, "FallAimSpeed");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mAtRange_s, "AtRange");
    getStaticParam(&mAtImpulse_s, "AtImpulse");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mReflectDamageRate_s, "ReflectDamageRate");
    getStaticParam(&mCanReflect_s, "CanReflect");
    getStaticParam(&mIsReflectToParent_s, "IsReflectToParent");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsBreakIceBlock_s, "IsBreakIceBlock");
    getStaticParam(&mIsAtHitPlayerIgnore_s, "IsAtHitPlayerIgnore");
    getStaticParam(&mIsDeleteAtHit_s, "IsDeleteAtHit");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mCallHitSEKey_s, "CallHitSEKey");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
    getStaticParam(&mTransOffset_s, "TransOffset");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

bool WithoutWeaponArrow::init_(sead::Heap* heap) { return true; }

void WithoutWeaponArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ArrowActorView*>(rawPtr(mActor));
    mAtAttrBc = *rawPtr(mAtAttr_s);

    if (static_cast<s32>(rawPtr(actor->mSub390)->mModeAc) == 2) {
        virtualCall<void>(this, 0xcu, 33u, actor->mDir25c, 0u, rodataStr<0x101732d4u>("発射"));
    } else {
        mFlag94 = 0u;
        const auto& zero = botw::global_at<sead::Vector3f, 0x10549dd0u>();
        mVec98.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(zero.x)));
        mVec98.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(zero.y)));
        mVec98.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(zero.z)));

        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0297e2f4u);
        pack->mCount = 0;

        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101732fcu>("NodeName"));
            virtualCall<void>(&mBindNodeName_s, 0x4u, 2u);
            botw::abi::call<void>(0x030ec604u, pack.ptr(), mBindNodeName_s.cstr(), key.ptr(), 0u,
                                  -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101732f0u>("RotOffset"));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mRotOffset_s), key.ptr(), -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101732e4u>("TransOffset"));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTransOffset_s), key.ptr(), -1);
        }
        aiChangeChildRaw(this, rodataStr<0x101732dcu>("所持"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0297e390u, 0u, 0u);
    }

    void* parent_raw = botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor));
    if (auto* parent =
            reinterpret_cast<ArrowActorView*>(dynamicCast<BaseActorTypeNode>(parent_raw, 0xe8u))) {
        mParentPosA4.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(parent->x)));
        mParentPosA4.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(parent->y)));
        mParentPosA4.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(parent->z)));
        mFlag96 = 1u;
        mFlag95 = 0u;
    } else {
        mFlag95 = 0u;
        mFlag96 = 0u;
    }

    auto* cur_actor = reinterpret_cast<ArrowActorView*>(rawPtr(mActor));
    if (void* rb = rawPtr(cur_actor->mRigidBodyF4))
        botw::abi::call<void>(0x0348799cu, rb);

    void* actor_ptr = rawPtr(mActor);
    auto* group = botw::abi::call<sead::SafeString*>(0x02c1960cu);
    virtualCall<void>(group, 0x4u, 2u);
    if (void* rb = botw::abi::call<void*>(0x037a7f44u, actor_ptr, group->cstr(),
                                          rodataStr<0x10173308u>("AtkEnemyBody"))) {
        botw::GuestLocal<be<u32>> layer(35u);
        botw::abi::call<void>(0x034878b0u, rb, layer.ptr());
    }
}

void WithoutWeaponArrow::calc_() {
    constexpr u32 kGetParent = 0x0378af6cu;
    constexpr u32 kClearParentLink = 0x0378b1f0u;
    constexpr u32 kCheckShouldFade = 0x0297c948u;
    constexpr u32 kCallXLinkEvent = 0x031abb78u;
    constexpr u32 kCleanupArrow = 0x0297cac0u;
    constexpr u32 kHasHitInfo = 0x02c19940u;
    constexpr u32 kGetHitInfo = 0x02c19904u;
    constexpr u32 kSetRigidBodyLayer = 0x034878b0u;
    constexpr u32 kZeroRigidBodyVel = 0x03489708u;
    constexpr u32 kGetDefaultGroupName = 0x02c1960cu;
    constexpr u32 kFindRigidBody = 0x037a7f44u;
    constexpr u32 kVec3Length = 0x03c6fcf0u;
    constexpr u32 kVec3DistSq = 0x03c6fcc8u;
    constexpr u32 kTickTimer = 0x037924b4u;

    if (isCurrentChildNamed(this, kKeyHold)) {
        if (static_cast<u8>(mFlag94) != 0u) {
            botw::abi::call<void>(kClearParentLink, detail::ptrOf(mActor), 0u);
            detail::vcallAt<void>(this, 0xc, 0x114, &mVec98, 0u, rodataStr<kKeyShoot>("発射"));
            return;
        }
        auto* child = vcallGetCurrentChild();
        if (child->callVirtual<u32>(0x24u) != 0u)
            detail::vcallAt<void>(this, 0xc, 0x144);
        return;
    }

    if (detail::vcallAt<u32>(this, 0xc, 0x184) != 0u) {
        void* parent_raw = botw::abi::call<void*>(kGetParent, detail::ptrOf(mActor));
        if (void* parent = uking::actor::dynamicCast<void, kArrowBaseActorType>(parent_raw)) {
            copyRawVec3(&mParentPosA4, 0, parent, 0x204, 0x214, 0x224);
            mFlag96 = 1u;
            botw::abi::call<void>(kClearParentLink, detail::ptrOf(mActor), 0u);
        }

        if (botw::abi::call<u32>(kCheckShouldFade, this) != 0u) {
            botw::abi::call<void>(kCallXLinkEvent, detail::ptrOf(mActor),
                                  rodataStr<kKeyFade>("Fade"));
            botw::abi::call<void>(kCleanupArrow, this);
            detail::vcallAt<void>(this, 0xc, 0x144);
            return;
        }

        auto* child = vcallGetCurrentChild();
        if (child->callVirtual<u32>(0x34u) == 0u)
            return;

        if (static_cast<u8>(mFlag95) == 0u && detail::readBool(*detail::ptrOf(mCanReflect_s))) {
            void* actor = detail::ptrOf(mActor);
            if (botw::abi::call<u32>(kHasHitInfo, actor) != 0u) {
                void* hit_info = botw::abi::call<void*>(kGetHitInfo, actor, 0u);
                if (((detail::readField<u32>(hit_info, 0x18) >> 1) & 1u) != 0u) {
                    void* cur_actor = detail::ptrOf(mActor);
                    mFlag95 = 1u;
                    botw::GuestLocal<sead::Vector3f> vel{};
                    copyRawVec3(vel.ptr(), 0, cur_actor, 0x25c, 0x260, 0x264);
                    if (void* rb = detail::readPtr(cur_actor, 0xf4)) {
                        botw::GuestLocal<be<u32>> layer_3(3u);
                        botw::abi::call<void>(kSetRigidBodyLayer, rb, layer_3.ptr());
                        botw::GuestLocal<be<u32>> layer_4(4u);
                        botw::abi::call<void>(kSetRigidBodyLayer, rb, layer_4.ptr());
                        botw::GuestLocal<be<u32>> layer_5(5u);
                        botw::abi::call<void>(kSetRigidBodyLayer, rb, layer_5.ptr());
                    }

                    if (detail::readBool(*detail::ptrOf(mIsReflectToParent_s)) &&
                        static_cast<u8>(mFlag96) != 0u) {
                        void* pos_actor = detail::ptrOf(mActor);
                        botw::GuestLocal<sead::Vector3f> actor_pos{};
                        copyRawVec3(actor_pos.ptr(), 0, pos_actor, 0x204, 0x214, 0x224);
                        const f32 speed = botw::abi::call<f32>(kVec3Length, vel.ptr());
                        const auto* reflect_offset = detail::ptrOf(mReflectOffset_s);
                        const f32 dx = (static_cast<f32>(mParentPosA4.x) +
                                        static_cast<f32>(reflect_offset->x)) -
                                       static_cast<f32>(actor_pos->x);
                        const f32 dy = (static_cast<f32>(mParentPosA4.y) +
                                        static_cast<f32>(reflect_offset->y)) -
                                       static_cast<f32>(actor_pos->y);
                        const f32 dz = (static_cast<f32>(mParentPosA4.z) +
                                        static_cast<f32>(reflect_offset->z)) -
                                       static_cast<f32>(actor_pos->z);
                        const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                        f32 dir_x = dx;
                        f32 dir_y = dy;
                        f32 dir_z = dz;
                        if (sq_len > 0.0f) {
                            const f32 inv = invSqrtEst(sq_len);
                            dir_x = dx * inv;
                            dir_y = dy * inv;
                            dir_z = dz * inv;
                        }
                        vel->x = dir_x * speed;
                        vel->y = dir_y * speed;
                        vel->z = dir_z * speed;
                        detail::vcallAt<void>(this, 0xc, 0x114, vel.ptr(), 1u,
                                              rodataStr<kKeyShoot>("発射"));
                        return;
                    }

                    botw::GuestLocal<sead::Vector3f> neg_vel{};
                    negateRawVec3(neg_vel.ptr(), vel.ptr());
                    detail::vcallAt<void>(this, 0xc, 0x114, neg_vel.ptr(), 1u,
                                          rodataStr<kKeyShoot>("発射"));
                    return;
                }
            }
        }

        botw::GuestLocal<u8> hit_fade(0u);
        botw::GuestLocal<u8> hit_ignore(0u);
        if (detail::vcallAt<u32>(this, 0xc, 0x12c, hit_fade.ptr(), hit_ignore.ptr()) != 0u) {
            if (*hit_fade != 0u) {
                botw::abi::call<void>(kCallXLinkEvent, detail::ptrOf(mActor),
                                      rodataStr<kKeyFade>("Fade"));
                botw::abi::call<void>(kCleanupArrow, this);
                detail::vcallAt<void>(this, 0xc, 0x144);
            }
            if (*hit_ignore == 0u) {
                botw::abi::call<void>(kCleanupArrow, this);
                if (!detail::readBool(*detail::ptrOf(mIsDeleteAtHit_s))) {
                    botw::abi::call<void>(kCallXLinkEvent, detail::ptrOf(mActor),
                                          rodataStr<kKeyFade>("Fade"));
                }
                detail::vcallAt<void>(this, 0xc, 0x144);
                return;
            }
            if (detail::readBool(*detail::ptrOf(mIsAtHitPlayerIgnore_s)))
                return;

            botw::abi::call<void>(kCleanupArrow, this);
            void* hit_actor = detail::ptrOf(mActor);
            if (void* rb = detail::readPtr(hit_actor, 0xf4)) {
                botw::abi::call<void>(kZeroRigidBodyVel, rb, detail::globalPtr(kZeroVecAddr),
                                      kStickEps);
                hit_actor = detail::ptrOf(mActor);
            }
            auto* group = botw::abi::call<sead::SafeString*>(kGetDefaultGroupName);
            detail::vcallAt<void>(group, 0x04, 0x1c);
            if (void* atk_rb =
                    botw::abi::call<void*>(kFindRigidBody, hit_actor, group->cstr(),
                                           rodataStr<kKeyAtkEnemyBody>("AtkEnemyBody"))) {
                botw::abi::call<void>(kZeroRigidBodyVel, atk_rb, detail::globalPtr(kZeroVecAddr),
                                      kStickEps);
            }
            detail::vcallAt<void>(this, 0xc, 0x144);
            return;
        }

        auto* cur_child = vcallGetCurrentChild();
        if (cur_child->callVirtual<u32>(0x2cu) != 0u || cur_child->callVirtual<u32>(0x24u) != 0u) {
            if (detail::vcallAt<u32>(this, 0xc, 0x134) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x124);
                return;
            }
            if (detail::vcallAt<u32>(this, 0xc, 0x13c) != 0u) {
                detail::vcallAt<void>(this, 0xc, 0x11c);
                return;
            }
            botw::abi::call<void>(kCleanupArrow, this);
            detail::vcallAt<void>(this, 0xc, 0x144);
            return;
        }

        void* range_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> pos{};
        copyRawVec3(pos.ptr(), 0, range_actor, 0x204, 0x214, 0x224);
        const f32 dist_sq =
            botw::abi::call<f32>(kVec3DistSq, pos.ptr(), detail::fieldPtr(this, 0xb0));
        const f32 range = static_cast<f32>(*detail::ptrOf(mAtRange_s));
        if (!(dist_sq < range * range))
            detail::vcallAt<void>(this, 0xc, 0x144);
        return;
    }

    if (isCurrentChildNamed(this, kKeyExplode)) {
        auto* child = vcallGetCurrentChild();
        if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u)
            detail::vcallAt<void>(this, 0xc, 0x144);
        return;
    }

    if (isCurrentChildNamed(this, kKeyStick)) {
        botw::abi::call<void>(kTickTimer, detail::fieldPtr(this, 0x88));
        if (!(detail::readField<f32>(this, 0x88) > kStickEps))
            detail::vcallAt<void>(this, 0xc, 0x144);
    }
}

void WithoutWeaponArrow::leave_() {}

bool WithoutWeaponArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a784u, 0x1048b7c8u, 0x101732a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173280u>>(type);
}

bool WithoutWeaponArrow::handleMessage_(const ksys::Message* message) {
    constexpr u32 kReflectMessage = 0x0800003au;
    constexpr s32 kGetData = 0x2c;
    if (message == nullptr || uking::actor::hasReceiverIndex(message))
        return false;
    if (uking::actor::getMessageType(message) != kReflectMessage)
        return false;
    if (detail::vcallAt<const ReflectInfo*>(message, 0x00, kGetData) == nullptr)
        return false;
    const auto* info = detail::vcallAt<const ReflectInfo*>(message, 0x00, kGetData);
    mVec98.x = info->mDir.x;
    mVec98.y = info->mDir.y;
    mVec98.z = info->mDir.z;
    mFlag94 = 1;
    mAtAttrBc = info->mAtAttr;
    return true;
}

BOTW_EXPORT(0x0297d4a4, &WithoutWeaponArrow::loadParams_);

BOTW_EXPORT(0x0297c644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297c698, &WithoutWeaponArrow::init_);
BOTW_EXPORT(0x0297c6a0, &WithoutWeaponArrow::enter_);
BOTW_EXPORT(0x0297cb24, &WithoutWeaponArrow::calc_);
BOTW_EXPORT(0x0297d4a0, &WithoutWeaponArrow::leave_);
BOTW_EXPORT(0x0297e444, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297e48c, &WithoutWeaponArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0297d7d8, &WithoutWeaponArrow::handleMessage_);

} // namespace uking::ai
