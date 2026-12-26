// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorNeckStateView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mDeleteState;
    BOTW_PAD(0x100, 0x3fc);
    gptr<const be<u32>> mFlagsPtr;
};
BOTW_CHECK_OFFSET(ActorNeckStateView, mDeleteState, 0xfc);
BOTW_CHECK_OFFSET(ActorNeckStateView, mFlagsPtr, 0x4fc);
struct NeckConfigSubView {
    BOTW_PAD(0x00, 0x3cc);
    be<f32> mVal3cc;
    BOTW_PAD(0x3d0, 0x0c);
    be<f32> mVal3dc;
};
BOTW_CHECK_OFFSET(NeckConfigSubView, mVal3cc, 0x3cc);
BOTW_CHECK_OFFSET(NeckConfigSubView, mVal3dc, 0x3dc);

struct NeckConfigMgrView {
    BOTW_PAD(0x00, 0x14);
    gptr<NeckConfigSubView> mSub;
};
BOTW_CHECK_OFFSET(NeckConfigMgrView, mSub, 0x14);
struct NeckObjView {
    BOTW_PAD(0x00, 0x38);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(NeckObjView, mVtable, 0x38);

struct NeckModelView {
    BOTW_PAD(0x00, 0x1c4);
    gptr<NeckObjView> mNeckObj;
};
BOTW_CHECK_OFFSET(NeckModelView, mNeckObj, 0x1c4);

struct ActorNeckModelView {
    BOTW_PAD(0x00, 0x38c);
    gptr<NeckModelView> mModel;
};
BOTW_CHECK_OFFSET(ActorNeckModelView, mModel, 0x38c);

struct NeckPoseQuery {
    be<u32> mVtable;
    be<f32> mVal04;
    be<f32> mVal08;
    be<f32> mVal0c;
    be<f32> mVal10;
    be<f32> mVal14;
    be<f32> mVal18;
    be<f32> mVal1c;
    be<f32> mVal20;
    be<f32> mVal24;
    be<f32> mVal28;
    be<f32> mVal2c;
    be<f32> mVal30;
    be<f32> mVal34;
    be<f32> mVal38;
    u8 mFlag3c;
    BOTW_PAD(0x3d, 3);
    be<f32> mVal40;
    be<f32> mVal44;
};
BOTW_CHECK_SIZE(NeckPoseQuery, 0x48);

/// Target that the awareness system found, with the group that holds it.
struct InterestTargetKey {
    be<u32> mGroup;
    be<s32> mIndex;
};
BOTW_CHECK_SIZE(InterestTargetKey, 0x08);

struct InterestTarget {
    BOTW_PAD(0x00, 0x04);
    ProcLink mLink;
};
BOTW_CHECK_OFFSET(InterestTarget, mLink, 0x04);

struct InterestTargets {
    BOTW_PAD(0x00, 0x1c4);
    std::array<gptr<be<s32>>, 4> mGroups;
    sead::Buffer<InterestTargetKey> mKeys;
    BOTW_PAD(0x1dc, 0x64);
    be<s32> mNum;

    /// Target at an index of the sorted list, or null if it is gone.
    const InterestTarget* get(u32 index) const {
        const auto& key = mKeys[index];
        const u32 group_index = key.mGroup;
        auto* group = detail::ptrOf(mGroups[group_index < mGroups.size() ? group_index : 0u]);
        if (key.mIndex >= *group)
            return nullptr;
        return botw::abi::call<const InterestTarget*>(0x03178318u, group,
                                                      static_cast<s32>(key.mIndex));
    }
};
BOTW_CHECK_OFFSET(InterestTargets, mGroups, 0x1c4);
BOTW_CHECK_OFFSET(InterestTargets, mKeys, 0x1d4);
BOTW_CHECK_OFFSET(InterestTargets, mNum, 0x240);

struct InterestActorView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<gptr<void>> mNeckCtrl;
    BOTW_PAD(0x3b8, 0x77c);
    be<u32> mFlagsB34;
    BOTW_PAD(0xb38, 0x4c);
    u8 mIsNeckCtrlEnabled;
};
BOTW_CHECK_OFFSET(InterestActorView, mNeckCtrl, 0x3b4);
BOTW_CHECK_OFFSET(InterestActorView, mFlagsB34, 0xb34);
BOTW_CHECK_OFFSET(InterestActorView, mIsNeckCtrlEnabled, 0xb84);

struct PlayerInfoView {
    BOTW_PAD(0x00, 0x34);
    ProcLink mPlayerLink;
};
BOTW_CHECK_OFFSET(PlayerInfoView, mPlayerLink, 0x34);

bool isPlayer(const ProcLink& link) { return botw::abi::call<u32>(0x03396390u, &link) != 0u; }

InterestTargets* searchTargets(ActorView* actor, f32 angle) {
    botw::abi::call<void>(0x0317d158u, detail::ptrOf(actor->mAwareness), angle);
    return static_cast<InterestTargets*>(detail::ptrOf(actor->mAwareness));
}

void lookAhead(void* neck_ctrl) { botw::abi::call<void>(0x03188c30u, neck_ctrl); }

void lookAt(void* neck_ctrl, ActorAccess* target) {
    const auto* position = botw::abi::call<const sead::Vector3f*>(0x030e3c50u, target->ptr());
    botw::abi::call<void>(0x03188bd0u, neck_ctrl, position);
    botw::abi::call<void>(0x03188c04u, neck_ctrl);
}
#endif
} // namespace

bool InterestNeckControl::init_() {
#if BOTW_GUEST_LAYOUT
    auto* mgr_slot = botw::guest_to_host<const gptr<NeckConfigMgrView>>(0x1046d6d8u);
    auto mgr1 = *mgr_slot;
    NeckConfigSubView* sub1 = mgr1 ? static_cast<NeckConfigSubView*>(mgr1->mSub) : nullptr;
    const f32 v1 = static_cast<f32>(sub1->mVal3cc);
    mInterestTime = v1;

    auto mgr2 = *mgr_slot;
    NeckConfigSubView* sub2 = mgr2 ? static_cast<NeckConfigSubView*>(mgr2->mSub) : nullptr;
    const f32 v2 = static_cast<f32>(sub2->mVal3dc);
    const f32 c_z = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d224u));
    const f32 c_zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d228u));
    const f32 t18 = static_cast<f32>(mInterestTime);
    mInterestTimer.mValue = t18;
    mInterestTimer.mInitialValue = t18;
    mInterestTimer.mRate = c_zero;
    mIgnoreTimer.mValue = c_zero;
    mIgnoreTimer.mInitialValue = c_zero;
    mIgnoreTimer.mRate = c_z;
    mIgnoreTime = v2;
    return true;
#else
    return true;
#endif
}

void InterestNeckControl::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 c_neg = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d224u));
    mFrameCount = 0;
    if (!(static_cast<f32>(mSearchAngle) < c_neg))
        return;
    auto* actor = reinterpret_cast<ActorNeckModelView*>(static_cast<void*>(mActor));
    auto* model = static_cast<NeckModelView*>(actor->mModel);
    if (!model)
        return;
    botw::GuestLocal<NeckPoseQuery> query;
    const f32 c_zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d228u));
    query->mVtable = 0x1017d1d4u;
    query->mVal04 = c_neg;
    query->mVal08 = c_neg;
    query->mVal0c = c_neg;
    query->mVal10 = c_neg;
    query->mVal14 = c_neg;
    query->mVal18 = c_neg;
    query->mVal1c = c_neg;
    query->mVal20 = c_neg;
    query->mVal24 = c_neg;
    query->mVal28 = c_neg;
    query->mVal2c = c_neg;
    query->mVal30 = c_neg;
    query->mVal34 = c_neg;
    query->mVal38 = c_zero;
    query->mFlag3c = 0u;
    query->mVal40 = c_neg;
    query->mVal44 = c_neg;
    auto* neck = static_cast<NeckObjView*>(model->mNeckObj);
    if (!neck)
        return;
    const u32 query_fn = static_cast<u32>(neck->mVtable[0x2c / 4]);
    if (botw::abi::call<s32>(query_fn, neck, query.ptr()) != 0)
        mSearchAngle = query->mVal08;
#endif
}

void InterestNeckControl::calc() {
#if BOTW_GUEST_LAYOUT
    static constexpr s32 kStartFrame = 3;
    static constexpr f32 kPlayerExtraAngle = 0.0872664601f;
    static constexpr u32 kIsLookingAtPlayer = 1u << 25;

    if (mFrameCount < kStartFrame) {
        mFrameCount = mFrameCount + 1;
        return;
    }

    auto* actor = actorView(mActor);
    if (actor == nullptr)
        return;
    const auto* neck_ctrl_holder = detail::ptrOf(
        static_cast<const InterestActorView*>(static_cast<const void*>(actor))->mNeckCtrl);
    if (neck_ctrl_holder == nullptr)
        return;
    auto* neck_ctrl = detail::ptrOf(*neck_ctrl_holder);

    if (!mInterestTimer.isRunning()) {
        mIgnoreTimer.update();
        if (!mIgnoreTimer.isRunning())
            mInterestTimer.start(mInterestTime);
    }

    const auto* npc =
        dynamicCast<InterestActorView, RuntimeType{0x104868f4u, 0x104868f8u, 0x1017d214u}>(actor);
    if (npc != nullptr && npc->mIsNeckCtrlEnabled == 0) {
        if (neck_ctrl != nullptr)
            lookAhead(neck_ctrl);
        return;
    }

    static constexpr RuntimeType kActorType{0x10485cd8u, 0x10485cdcu, 0x1017d1c4u};
    ActorAccess player;
    player.acquire<kActorType>(
        detail::readGlobalPtr<const PlayerInfoView>(0x10463f38u)->mPlayerLink);
    if ((npc->mFlagsB34 & kIsLookingAtPlayer) != 0u) {
        lookAt(neck_ctrl, &player);
        return;
    }
    if (detail::ptrOf(actor->mAwareness) == nullptr)
        return;

    const auto* targets = searchTargets(actor, mSearchAngle);
    const auto* target = targets->mNum > 0 ? targets->get(0) : nullptr;
    if (target == nullptr) {
        mInterestTimer.start(mInterestTime);
        if (neck_ctrl != nullptr)
            lookAhead(neck_ctrl);
        return;
    }

    bool is_player_ignored = false;
    if (isPlayer(target->mLink) && !mInterestTimer.isRunning() && *mIgnorePlayerByTimePass) {
        is_player_ignored = true;
        targets = static_cast<const InterestTargets*>(detail::ptrOf(actor->mAwareness));
        target = targets->mNum > 1 ? targets->get(1) : nullptr;
        if (target == nullptr) {
            if (neck_ctrl != nullptr)
                lookAhead(neck_ctrl);
            return;
        }
    }

    if (isPlayer(target->mLink)) {
        searchTargets(actor, mSearchAngle + kPlayerExtraAngle);
        if (botw::abi::call<u32>(0x02d3e248u, player.ptr()) != 0u) {
            mInterestTimer.start(mInterestTime);
        } else {
            mInterestTimer.update();
            if (!mInterestTimer.isRunning())
                mIgnoreTimer.start(mIgnoreTime);
        }
    } else if (!is_player_ignored) {
        mInterestTimer.start(mInterestTime);
    }

    ActorAccess target_actor;
    target_actor.acquire<kActorType>(target->mLink);
    if (neck_ctrl != nullptr)
        lookAt(neck_ctrl, &target_actor);
#endif
}

void InterestNeckControl::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorNeckStateView*>(static_cast<void*>(mActor));
    if (!actor)
        return;
    if (static_cast<u32>(actor->mDeleteState) != 0)
        return;
    if (const be<u32>* flags = actor->mFlagsPtr) {
        if ((static_cast<u32>(*flags) & (1u << 17)) != 0u)
            return;
    }
    botw::abi::tail_call<void>(0x02950880u, actor);
#endif
}

BOTW_EXPORT(0x029c2fd8, &InterestNeckControl::init_);
BOTW_EXPORT(0x029c3044, &InterestNeckControl::enter);
BOTW_EXPORT(0x029c3128, &InterestNeckControl::calc);
BOTW_EXPORT(0x029c36a4, &InterestNeckControl::leave);

InterestNeckControl* InterestNeckControl::construct(InterestNeckControl* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<InterestNeckControl*>(kOperatorNew,
                                                     static_cast<u32>(sizeof(InterestNeckControl)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017d264u);
        self->mIgnorePlayerByTimePass = nullptr;
        self->mInterestTime = 0.0f;
        self->mIgnoreTime = 0.0f;
        self->mSearchAngle = -1.0f;
        self->mFrameCount = 0;
        self->mInterestTimer.mValue = 0.0f;
        self->mInterestTimer.mInitialValue = 0.0f;
        self->mInterestTimer.mRate = 0.0f;
        self->mIgnoreTimer.mValue = 0.0f;
        self->mIgnoreTimer.mInitialValue = 0.0f;
        self->mIgnoreTimer.mRate = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c2ed8, &InterestNeckControl::construct);

} // namespace uking::behavior
