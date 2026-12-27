// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelRecognizeTarget.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LynelRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb38u, 0x1048cb34u, 0x10123528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123508u>>(type);
}

bool LynelRecognizeTarget::init_(sead::Heap* heap) { return true; }

void LynelRecognizeTarget::leave_() {
    auto* state = actorState(rawPtr(mActor));
    state->mActorFlags2 = static_cast<u32>(state->mActorFlags2) & ~0x01000000u;
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 92u, 0u, 0.0f);
}

void LynelRecognizeTarget::loadParams_() {
    getStaticParam(&mAttensionStartPoint_s, "AttensionStartPoint");
    getStaticParam(&mObserveEndPoint_s, "ObserveEndPoint");
    getStaticParam(&mDrawnWeaponPoint_s, "DrawnWeaponPoint");
    getStaticParam(&mWeaponAimPoint_s, "WeaponAimPoint");
    getStaticParam(&mAttackPoint_s, "AttackPoint");
    getStaticParam(&mDashPoint_s, "DashPoint");
    getStaticParam(&mAppPoint_s, "AppPoint");
    getStaticParam(&mHorseRidePoint_s, "HorseRidePoint");
    getStaticParam(&mDamagePoint_s, "DamagePoint");
    getStaticParam(&mTrickedMaskPoint_s, "TrickedMaskPoint");
    getStaticParam(&mBombPoint_s, "BombPoint");
    getStaticParam(&mAimPoint_s, "AimPoint");
    getStaticParam(&mNearDistPoint_s, "NearDistPoint");
    getStaticParam(&mMiddleDistPoint_s, "MiddleDistPoint");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mTiredPoint_s, "TiredPoint");
    getStaticParam(&mForceBattleStartTime_s, "ForceBattleStartTime");
    getStaticParam(&mNearDistance_s, "NearDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mAimAngle_s, "AimAngle");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
    getAITreeVariable(&mLynelAreaAlarmPoint_a, "LynelAreaAlarmPoint");
}

BOTW_EXPORT(0x0274cf74, &LynelRecognizeTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274a498, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
void LynelRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    using LynelActorType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10123600u>;

    mForceBattleTimer = static_cast<f32>(static_cast<s32>(*rawPtr(mForceBattleStartTime_s)));
    auto* actor = rawPtr(mActor);
    if (mHasAlarmTarget == 0u) {
        void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0x390u));
        const bool clear = botw::abi::call<u32>(0x030e9a80u, sub, 0u) == 0u &&
                           (static_cast<u32>(*rawPtr(mLynelAIFlags_a)) & 1u) == 0u;
        mHasAlarmTarget = clear ? 0u : 1u;
        if (mHasAlarmTarget == 0u && dynamicCast<LynelActorType>(actor, 0xe8u) != nullptr) {
            mHasAlarmTarget = static_cast<u8>(
                botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(actor) + 0x998u,
                                     reinterpret_cast<u8*>(actor) + 0x844u));
        }
    }

    const u32 flags = static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u));
    if ((flags & 0x02000000u) != 0u) {
        botw::abi::call<void>(0x0274b118u, this, 1u);
        const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
        if (pt >= static_cast<f32>(static_cast<s32>(*rawPtr(mObserveEndPoint_s))))
            botw::abi::call<void>(0x0274b2a4u, this);
        else if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s))))
            botw::abi::call<void>(0x0274b460u, this);
        else
            botw::abi::call<void>(0x0274b374u, this);
    } else if ((flags & 0x01000000u) != 0u) {
        botw::abi::call<void>(0x0274b118u, this, 1u);
        const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
        if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s))))
            botw::abi::call<void>(0x0274b460u, this);
        else
            botw::abi::call<void>(0x0274b374u, this);
    } else {
        mAlarmPoint = 0;
        botw::abi::call<void>(0x0274b54cu, this);
        botw::abi::call<void>(0x0274b5a0u, this);
    }
    fieldAt<be<u32>>(actor, 0x364u) =
        static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x01000000u;
}

BOTW_EXPORT(0x0274a4ec, &LynelRecognizeTarget::init_);
BOTW_EXPORT(0x0274b65c, &LynelRecognizeTarget::enter_);
void LynelRecognizeTarget::calc_() {
    auto* actor = rawPtr(mActor);
    if (void* sub = virtualCall<void*>(actor, 0xe8u, 126u); sub != nullptr) {
        if (virtualCall<s32>(sub, 0x1cu, 3u) > 0 && virtualCall<s32>(sub, 0x1cu, 7u) > 1)
            mHasAlarmTarget = 1u;
    }

    if (static_cast<f32>(mTimer84) > 0.0f) {
        botw::abi::call<void>(0x0379241cu, &mTimer84, -1.0f);
        if (static_cast<f32>(mTimer84) <= 0.0f)
            virtualCall<void>(rawPtr(mActor), 0xe8u, 92u, 0u, 0.0f);
    }

    auto* child = vcallGetCurrentChild();
    const u32 child_changeable = virtualCall<u32>(child, 0x0Cu, 5u);

    if (!aiIsCurrentChildRaw(this, rodataStr<0x1012370cu>(""))) {
        botw::abi::call<void>(0x0274b118u, this, (child_changeable ^ 1u) & 0xffu);
        *rawPtr(mLynelAreaAlarmPoint_a) = 0;

        auto* cur_actor = rawPtr(mActor);
        if (!aiIsCurrentChildRaw(this, rodataStr<0x10123714u>(""))) {
            const u32 target = botw::abi::call<u32>(0x0294ecd8u, cur_actor);
            botw::abi::call<void>(0x029505e4u, cur_actor, target);
        } else {
            botw::abi::call<void>(0x02950880u, cur_actor);
        }

        if (aiIsCurrentChildRaw(this, rodataStr<0x1012371cu>("")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x10123724u>(""))) {
            if (static_cast<s32>(mAlarmPoint) < 1) {
                botw::abi::call<void>(0x031251acu, &mTimer88,
                                      static_cast<f32>(botw::global_at<be<f32>, 0x10123694u>()));
                botw::abi::call<void>(0x031251acu, &mTimer90, -1.0f);
            } else {
                mTiredTimer = 0.0f;
                botw::abi::call<void>(0x031251acu, &mTimer90, -1.0f);
            }
        }
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            setFailed();
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1012372cu>(""))) {
            const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
            if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mObserveEndPoint_s)))) {
                if (pt < static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s))))
                    botw::abi::call<void>(0x0274b460u, this);
                else
                    botw::abi::call<void>(0x0274b374u, this);
                return;
            }
            botw::abi::call<void>(0x0274b8c8u, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x10123744u>(""))) {
            botw::abi::call<void>(0x0274b2a4u, this);
            return;
        }
        if (!aiIsCurrentChildRaw(this, rodataStr<0x10123754u>(""))) {
            setFinished();
            return;
        }
        botw::abi::call<void>(0x0274b8c8u, this);
        return;
    }

    if (child_changeable != 0u) {
        bool check_tired = false;
        if (aiIsCurrentChildRaw(this, rodataStr<0x1012371cu>(""))) {
            const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
            if (pt >= static_cast<f32>(static_cast<s32>(*rawPtr(mObserveEndPoint_s)))) {
                botw::abi::call<void>(0x0274b8c8u, this);
                return;
            }
            if (pt >= static_cast<f32>(static_cast<s32>(*rawPtr(mAttensionStartPoint_s)))) {
                botw::abi::call<void>(0x0274b374u, this);
                return;
            }
            check_tired = true;
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123724u>(""))) {
            const f32 pt = static_cast<f32>(static_cast<s32>(mAlarmPoint));
            if (pt >= static_cast<f32>(static_cast<s32>(*rawPtr(mObserveEndPoint_s)))) {
                botw::abi::call<void>(0x0274b8c8u, this);
                return;
            }
            check_tired = true;
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123714u>(""))) {
            if (static_cast<s32>(mAlarmPoint) > 0) {
                botw::abi::call<void>(0x0274b8c8u, this);
                return;
            }
        }

        if (check_tired) {
            if (botw::abi::call<u32>(0x0274ac6cu, this) != 0u &&
                static_cast<s32>(mAlarmPoint) <= 0 &&
                botw::abi::call<u32>(0x0274b998u, this) != 0u &&
                (static_cast<u32>(*rawPtr(mLynelAIFlags_a)) & 0x10u) == 0u) {
                botw::abi::call<void>(0x0274bb28u, this);
                return;
            }
            if (static_cast<f32>(mForceBattleTimer) < 0.0f) {
                botw::abi::call<void>(0x0274bbdcu, this);
            }
        }
    }

    auto* cur_child = vcallGetCurrentChild();
    auto* target_pos = botw::abi::call<sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10123738u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0274cba8u});
    cur_child->setDynamicParamImpl<0x0274cd68u>(target_pos, key.ptr(), pmf.ptr());
}

BOTW_EXPORT(0x0274bcac, &LynelRecognizeTarget::calc_);
BOTW_EXPORT(0x0274c46c, &LynelRecognizeTarget::leave_);
BOTW_EXPORT(0x0274c49c, &LynelRecognizeTarget::loadParams_);

} // namespace uking::ai
