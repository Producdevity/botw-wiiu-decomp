// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelNoticeAttacked.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using LynelActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10122f88u>;

struct LynelActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> x;
    BOTW_PAD(0x208, 0x0c);
    be<f32> y;
    BOTW_PAD(0x218, 0x0c);
    be<f32> z;
    BOTW_PAD(0x228, 0x770);
    u8 mTargetLink998[0x0c];
};
BOTW_CHECK_OFFSET(LynelActorView, x, 0x204);
BOTW_CHECK_OFFSET(LynelActorView, y, 0x214);
BOTW_CHECK_OFFSET(LynelActorView, z, 0x224);
BOTW_CHECK_OFFSET(LynelActorView, mTargetLink998, 0x998);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

bool LynelNoticeAttacked::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb1cu, 0x1048cb20u, 0x10122f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122f28u>>(type);
}

bool LynelNoticeAttacked::init_(sead::Heap* heap) { return true; }

void LynelNoticeAttacked::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 reset_time = static_cast<s32>(*rawPtr(mRepeatResetTime_s));
    if (reset_time > 0) {
        const f32 t = static_cast<f32>(reset_time);
        mResetTimer0 = t;
        mResetTimer1 = t;
        mResetTimer2 = -1.0f;
    } else {
        mResetTimer0 = 1.0f;
        mResetTimer1 = 1.0f;
        mResetTimer2 = 0.0f;
    }

    auto* actor = reinterpret_cast<LynelActorView*>(rawPtr(mActor));
    mStartPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->x)));
    mStartPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->y)));
    mStartPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->z)));

    auto* repeat_num = rawPtr(mLynelNoticeAttackRepeatNum_a);
    *repeat_num = static_cast<s32>(*repeat_num) + 1;

    if (static_cast<s32>(*rawPtr(mLynelNoticeAttackRepeatNum_a)) >
            static_cast<s32>(*rawPtr(mRepeatMax_s)) &&
        botw::abi::call<u32>(0x02747f98u, this) != 0u) {
        *rawPtr(mLynelNoticeAttackRepeatNum_a) = 0;
        botw::GuestLocal<sead::Vector3f> home_pos;
        botw::abi::call<void>(0x0379864cu, rawPtr(mActor), home_pos.ptr());

        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02748a0cu);
        pack->mCount = 0;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10122fd8u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), home_pos.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x10122fe4u>("強制帰還"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02748aa8u, 0u, 0u);
        return;
    }

    void* attacker_link = botw::abi::call<void*>(0x0294bf4cu, rawPtr(mActor));
    if (botw::abi::call<u32>(0x0378da88u, attacker_link) != 0u) {
        if (auto* lynel = reinterpret_cast<LynelActorView*>(
                dynamicCast<LynelActorTypeNode>(rawPtr(mActor), 0xe8u))) {
            if (botw::abi::call<u32>(0x0378daccu, lynel->mTargetLink998, attacker_link) != 0u) {
                botw::abi::call<void>(0x0274800cu, this);
                return;
            }
        }
    }
    botw::abi::call<void>(0x02748170u, this);
}

void LynelNoticeAttacked::leave_() {}

void LynelNoticeAttacked::loadParams_() {
    getStaticParam(&mRepeatMax_s, "RepeatMax");
    getStaticParam(&mRepeatResetTime_s, "RepeatResetTime");
    getStaticParam(&mForceReturnDistFromHomePos_s, "ForceReturnDistFromHomePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mLynelNoticeAttackRepeatNum_a, "LynelNoticeAttackRepeatNum");
}

bool LynelNoticeAttacked::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelNoticeAttacked::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02748d24, &LynelNoticeAttacked::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02747f3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02747f90, &LynelNoticeAttacked::init_);
BOTW_EXPORT(0x02748218, &LynelNoticeAttacked::enter_);
BOTW_EXPORT(0x027485d0, &LynelNoticeAttacked::leave_);
BOTW_EXPORT(0x027485d4, &LynelNoticeAttacked::loadParams_);

BOTW_EXPORT(0x02748de0, &LynelNoticeAttacked::isFinished);
BOTW_EXPORT(0x02748e1c, &LynelNoticeAttacked::isFailed);

} // namespace uking::ai
