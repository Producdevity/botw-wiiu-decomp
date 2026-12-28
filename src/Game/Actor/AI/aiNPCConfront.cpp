// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiNPCConfront.h"
#include "math/seadVector.h"

namespace uking::ai {

namespace {

using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012e318u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012e2e8u>;

constexpr u32 kParamPackCtorCallback = 0x027999f4u;
constexpr u32 kParamPackDtorCallback = 0x02799a90u;
constexpr f32 kEps = 1.1920928955078125e-07f;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct InlineParamPackBuf {
    u8 entries[52 * 32]{};
    be<s32> count{};
};

void copyVec3Raw(sead::Vector3f& dst, const sead::Vector3f& src) {
    fieldAt<be<u32>>(&dst, 0x0u) = fieldAt<be<u32>>(&src, 0x0u);
    fieldAt<be<u32>>(&dst, 0x4u) = fieldAt<be<u32>>(&src, 0x4u);
    fieldAt<be<u32>>(&dst, 0x8u) = fieldAt<be<u32>>(&src, 0x8u);
}

void changeChildWithVec3(ksys::act::ai::Ai* self, const char* child_name, const char* key_name,
                         const sead::Vector3f* value) {
    botw::GuestLocal<InlineParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, kParamPackCtorCallback);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> key(key_name);
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), value, key.ptr(), -1);
    aiChangeChildRaw(self, child_name,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, kParamPackDtorCallback, 0u, 0u);
}

} // namespace

bool NPCConfront::init_(sead::Heap* heap) {
    (void)heap;
    struct NpcGParamObjView {
        BOTW_PAD(0x00, 0x9c);
        u8 mField9c{};
    };
    BOTW_CHECK_OFFSET(NpcGParamObjView, mField9c, 0x9c);
    struct NpcActorFlagsView {
        BOTW_PAD(0x00, 0xb34);
        be<u32> mFlagsB34{};
    };
    BOTW_CHECK_OFFSET(NpcActorFlagsView, mFlagsB34, 0xb34);

    auto* gparam = rawPtr(rawPtr(actorView(rawPtr(mActor))->mParamHandler)->mGParamList);
    auto* obj = static_cast<const NpcGParamObjView*>(getGParamListObj(gparam, 38u));
    mField4c = obj->mField9c;

    if (auto* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<NpcActorFlagsView*>(npc);
        view->mFlagsB34 = static_cast<u32>(view->mFlagsB34) | 4u;
    }
    return true;
}

void NPCConfront::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mHasNpcFlag23 = 0u;
    mIsEmitterAlert = 0u;
    mIsReacting = 0u;
    mReleaseTimerStarted = 0u;
    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
    mGuardCount = 0;

    if (void* npc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u)) {
        if ((static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) & 0x00800000u) != 0u)
            mHasNpcFlag23 = 1u;
    }

    if (rawPtr(mTerrorEmitter_d) != nullptr) {
        if (botw::abi::call<u32>(0x03396390u, rawPtr(mTerrorEmitter_d)) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> handle;
            handle->ptr4 = 0u;
            handle->flag0 = 0u;
            handle->flag8 = 0u;

            void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
            const s32 idx = static_cast<s32>(fieldAt<be<s32>>(mgr, 0x38u));
            u32 acquired = 0u;
            if (idx != -1) {
                void* lock =
                    botw::abi::call<void*>(0x0378d87cu, rawPtr(fieldAt<gptr<void>>(mgr, 0x34u)));
                void* target =
                    botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(mgr, 0x34u)),
                                           idx, fieldAt<u8>(mgr, 0x3cu));
                if (target != nullptr) {
                    void* cast_t = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    acquired = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), cast_t);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
                if (acquired != 0u) {
                    if (botw::abi::call<u32>(0x02d3df54u, handle.ptr()) != 0u) {
                        botw::GuestLocal<sead::SafeString> key(
                            rodataStr<0x1012e340u>("TerrorSword"));
                        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
                    } else if (botw::abi::call<u32>(0x02d3d5acu, handle.ptr()) != 0u) {
                        botw::GuestLocal<sead::SafeString> key(
                            rodataStr<0x1012e34cu>("TerrorArrow"));
                        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
                    }
                }
            } else {
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        } else if (botw::abi::call<u32>(0x0339488cu, rawPtr(mTerrorEmitter_d), 0xffb4932fu) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> handle;
            handle->ptr4 = 0u;
            handle->flag8 = 0u;
            handle->flag0 = 0u;

            if (void* em = rawPtr(mTerrorEmitter_d)) {
                const s32 idx = static_cast<s32>(fieldAt<be<s32>>(em, 0x4u));
                if (idx != -1) {
                    void* lock =
                        botw::abi::call<void*>(0x0378d87cu, rawPtr(fieldAt<gptr<void>>(em, 0x0u)));
                    void* target =
                        botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(em, 0x0u)),
                                               idx, fieldAt<u8>(em, 0x8u));
                    if (target != nullptr) {
                        void* cast_t = dynamicCast<ActorTypeNode>(target, 0xe8u);
                        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast_t);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                } else {
                    botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
                }
                botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e370u>("TerrorBomb"));
                botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(), key.ptr());
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        }
    }

    if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) != 0u &&
        !static_cast<bool>(*rawPtr(mIsSitting_d))) {
        botw::abi::call<void>(0x027973c8u, this);
        botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
        mIsReacting = 1u;

        botw::GuestLocal<InlineParamPackBuf> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, kParamPackCtorCallback);
        pack->count = 0;

        const sead::Vector3f* src = (mIsEmitterPlayerTerror != 0u)
                                        ? botw::abi::call<const sead::Vector3f*>(0x02b62a40u)
                                        : rawPtr(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> pos;
        copyVec3Raw(*pos.ptr(), *src);

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012e358u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x1012e37cu>("反応する"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, kParamPackDtorCallback, 0u, 0u);
        return;
    }

    const bool has_weapon = botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) != 0u;
    const bool is_sitting = static_cast<bool>(*rawPtr(mIsSitting_d));
    if (has_weapon && !is_sitting) {
        changeChildWithVec3(this, rodataStr<0x1012e338u>("抜刀"),
                            rodataStr<0x1012e358u>("TargetPos"), rawPtr(mTargetPos_d));
        return;
    }
    if (!is_sitting && mField4c == 0u &&
        botw::abi::call<u32>(0x02797538u, this, rawPtr(mTargetPos_d)) == 0u) {
        changeChildWithVec3(this, rodataStr<0x1012e364u>("気付く"),
                            rodataStr<0x1012e358u>("TargetPos"), rawPtr(mTargetPos_d));
        return;
    }

    aiChangeChildRaw(this, rodataStr<0x1012e38cu>("アラート"));
}

void NPCConfront::changeToReact_(const sead::Vector3f& target_pos) {
    mIsReacting = 1u;
    changeChildWithVec3(this, rodataStr<0x1012e428u>("反応する"),
                        rodataStr<0x1012e3e8u>("TargetPos"), &target_pos);
}

void NPCConfront::tryReactOrGuard_(const sead::Vector3f& target_pos, bool recheck_sitting) {
    if (!static_cast<bool>(*rawPtr(mIsSitting_d)) && mField4c == 0u &&
        botw::abi::call<u32>(0x02797538u, this, &target_pos) == 0u &&
        (!recheck_sitting || !static_cast<bool>(*rawPtr(mIsSitting_d)))) {
        changeToReact_(target_pos);
        return;
    }
    botw::abi::call<void>(0x02797cd0u, this);
}

void NPCConfront::tryTurnToBehind_() {
    if (mField4c != 0u || static_cast<bool>(*rawPtr(mIsSitting_d)))
        return;

    botw::GuestLocal<sead::Vector3f> behind_pos;
    if (botw::abi::call<u32>(0x02b66890u, behind_pos.ptr(),
                             static_cast<u8*>(static_cast<void*>(rawPtr(mActor))) + 0x1f8u,
                             static_cast<f32>(*rawPtr(mDirectTurnAngle_s))) != 0u) {
        return;
    }

    const f32 yaw = botw::abi::call<f32>(0x02797fa8u, this, behind_pos.ptr());
    botw::GuestLocal<sead::Vector3f> target_rot;
    target_rot->x = 0.0f;
    target_rot->y = yaw;
    target_rot->z = 0.0f;

    botw::GuestLocal<sead::Vector3f> self_pos;
    copyVec3Raw(*self_pos.ptr(), actorPosition(rawPtr(mActor)));

    botw::GuestLocal<InlineParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, kParamPackCtorCallback);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x1012e3e8u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), self_pos.ptr(), pos_key.ptr(), -1);
    botw::GuestLocal<sead::SafeString> rot_key(rodataStr<0x1012e400u>("TargetRot"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_rot.ptr(), rot_key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x1012e438u>("振り向く"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, kParamPackDtorCallback, 0u, 0u);
}

void NPCConfront::handleDrawWeapon_(const sead::Vector3f& target_pos) {
    if (aiIsChildFinished(vcallGetCurrentChild())) {
        if (!static_cast<bool>(*rawPtr(mIsSitting_d)) && mField4c == 0u &&
            botw::abi::call<u32>(0x02797538u, this, &target_pos) == 0u) {
            changeChildWithVec3(this, rodataStr<0x1012e3f4u>("気付く"),
                                rodataStr<0x1012e3e8u>("TargetPos"), &target_pos);
            return;
        }
        aiChangeChildRaw(this, rodataStr<0x1012e418u>("アラート"));
        return;
    }

    if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) == 0u)
        return;
    botw::abi::call<void>(0x027973c8u, this);
    botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
    tryReactOrGuard_(target_pos, false);
}

void NPCConfront::handleAlert_(const sead::Vector3f& target_pos) {
    if (aiIsChildFinished(vcallGetCurrentChild())) {
        aiSetFinished(this);
        return;
    }

    if (mReleaseTimerStarted != 0u) {
        if (static_cast<f32>(mReleaseTimer.value) > kEps) {
            botw::abi::call<void>(0x037924b4u, &mReleaseTimer);
            if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) == 0u) {
                tryTurnToBehind_();
                return;
            }
            botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
            tryReactOrGuard_(target_pos, true);
            return;
        }

        if (static_cast<bool>(*rawPtr(mIsSitting_d))) {
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            aiSetFinished(this);
            return;
        }
        if (static_cast<bool>(*rawPtr(mIsNeedUnEquipWeapon_d)) &&
            botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) == 0u) {
            aiChangeChildRaw(this, rodataStr<0x1012e3d8u>("納刀"));
            return;
        }
        aiSetFinished(this);
        return;
    }

    if (static_cast<bool>(*rawPtr(mIsTimeOver_d)) ||
        (mHasNpcFlag23 == 0u && !(static_cast<f32>(mTerrorCheckTimer.value) > kEps))) {
        mReleaseTimerStarted = 1u;
        const f32 time = static_cast<f32>(*rawPtr(mReleaseTime_s)) * 30.0f;
        mReleaseTimer.step = -1.0f;
        mReleaseTimer.value = time;
        mReleaseTimer.prevValue = time;
    }

    if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) == 0u) {
        tryTurnToBehind_();
        return;
    }
    botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
    tryReactOrGuard_(target_pos, true);
}

void NPCConfront::handleTurnAround_(const sead::Vector3f& target_pos) {
    if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) != 0u) {
        botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
        if (botw::abi::call<u32>(0x02797538u, this, &target_pos) == 0u)
            changeToReact_(target_pos);
        else
            botw::abi::call<void>(0x02797cd0u, this);
    } else {
        auto* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child))
            aiChangeChildRaw(this, rodataStr<0x1012e418u>("アラート"));
    }

    boss::propagateVec3Param<0x1012e3e8u, 0x0279998cu, 0x0279a18cu>(vcallGetCurrentChild(),
                                                                    "TargetPos", &target_pos);
}

void NPCConfront::calc_() {
    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) > 0) {
        mIsEmitterPlayerTerror =
            static_cast<u8>(botw::abi::call<u32>(0x03396390u, rawPtr(mTerrorEmitter_d)));
        const f32 delay = std::fma(randomF32(globalRandom()), 60.0f, 180.0f);
        mTerrorCheckTimer.step = -1.0f;
        mTerrorCheckTimer.prevValue = delay;
        mTerrorCheckTimer.value = delay;
    }
    botw::abi::call<void>(0x037924b4u, &mTerrorCheckTimer);

    if (botw::abi::call<u32>(0x0378da88u, rawPtr(mTerrorEmitter_d)) != 0u) {
        mIsEmitterAlert =
            static_cast<u8>(botw::abi::call<u32>(0x02b71a30u, rawPtr(mTerrorEmitter_d)));
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    copyVec3Raw(*target_pos.ptr(), *rawPtr(mTargetPos_d));
    if (mIsEmitterPlayerTerror != 0u ||
        (mIsEmitterAlert != 0u &&
         botw::abi::call<u32>(0x0378da88u, rawPtr(mTerrorEmitter_d)) == 0u)) {
        copyVec3Raw(*target_pos.ptr(), *botw::abi::call<const sead::Vector3f*>(0x02b62a40u));
        void* player = botw::abi::call<void*>(0x02b62ba8u);
        botw::abi::call<void>(0x02b41b24u, rawPtr(mActor), player);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012e3d0u>("抜刀"))) {
        handleDrawWeapon_(*target_pos.ptr());
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e418u>("アラート"))) {
        handleAlert_(*target_pos.ptr());
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e40cu>("ガード"))) {
        if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) != 0u) {
            botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
            botw::abi::call<void>(0x02797cd0u, this);
        }
        auto* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            aiChangeChildRaw(this, rodataStr<0x1012e418u>("アラート"));
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e3e0u>("反撃"))) {
        auto* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            mGuardCount = 0;
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            aiChangeChildRaw(this, rodataStr<0x1012e418u>("アラート"));
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e3d8u>("納刀"))) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            aiSetFinished(this);
        } else {
            if (botw::abi::call<u32>(0x0279726cu, this, &mIsTargetLinked) == 0u)
                return;
            const f32 time = static_cast<f32>(*rawPtr(mReleaseTime_s)) * 30.0f;
            mReleaseTimer.step = -1.0f;
            mReleaseTimer.prevValue = time;
            mReleaseTimer.value = time;
            botw::abi::call<void>(0x027973c8u, this);
            botw::abi::call<void>(0x02797450u, this, &mReactTargetPos);
            tryReactOrGuard_(*target_pos.ptr(), false);
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012e438u>("振り向く"))) {
        handleTurnAround_(*target_pos.ptr());
    } else {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1012e3f4u>("気付く")) &&
            !aiIsCurrentChildRaw(this, rodataStr<0x1012e428u>("反応する"))) {
            return;
        }
        if (!aiIsChildFinished(vcallGetCurrentChild()))
            return;
        if (mIsReacting != 0u) {
            mIsReacting = 0u;
            botw::abi::call<void>(0x02797cd0u, this);
        } else {
            aiChangeChildRaw(this, rodataStr<0x1012e418u>("アラート"));
        }
    }
}

void NPCConfront::leave_() { botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1); }

void NPCConfront::loadParams_() {
    getStaticParam(&mCounterGuardCount_s, "CounterGuardCount");
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mCounterRate_s, "CounterRate");
    getStaticParam(&mDirectTurnAngle_s, "DirectTurnAngle");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCConfront::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce34u, 0x1048ce30u, 0x1012e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012e2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012e2b8u>>(type);
}

BOTW_EXPORT(0x027971b0, &NPCConfront::init_);
BOTW_EXPORT(0x02797700, &NPCConfront::enter_);
BOTW_EXPORT(0x027980bc, &NPCConfront::calc_);
BOTW_EXPORT(0x02798ee0, &NPCConfront::leave_);
BOTW_EXPORT(0x02798eec, &NPCConfront::loadParams_);

BOTW_EXPORT(0x0279715c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0279a320, &NPCConfront::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
