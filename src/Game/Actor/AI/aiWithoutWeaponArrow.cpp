// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWithoutWeaponArrow.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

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
BOTW_EXPORT(0x0297d4a0, &WithoutWeaponArrow::leave_);
BOTW_EXPORT(0x0297e444, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297e48c, &WithoutWeaponArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0297d7d8, &WithoutWeaponArrow::handleMessage_);

} // namespace uking::ai
