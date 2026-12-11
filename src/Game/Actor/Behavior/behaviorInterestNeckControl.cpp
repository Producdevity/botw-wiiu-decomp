// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"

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
#endif
} // namespace

bool InterestNeckControl::init_() {
#if BOTW_GUEST_LAYOUT
    auto* mgr_slot = botw::guest_to_host<const gptr<NeckConfigMgrView>>(0x1046d6d8u);
    auto mgr1 = *mgr_slot;
    NeckConfigSubView* sub1 = mgr1 ? static_cast<NeckConfigSubView*>(mgr1->mSub) : nullptr;
    const f32 v1 = static_cast<f32>(sub1->mVal3cc);
    mTimer18 = v1;

    auto mgr2 = *mgr_slot;
    NeckConfigSubView* sub2 = mgr2 ? static_cast<NeckConfigSubView*>(mgr2->mSub) : nullptr;
    const f32 v2 = static_cast<f32>(sub2->mVal3dc);
    const f32 c_z = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d224u));
    const f32 c_zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d228u));
    const f32 t18 = static_cast<f32>(mTimer18);
    mVec28.x = t18;
    mVec28.y = t18;
    mVec28.z = c_zero;
    mVec34.x = c_zero;
    mVec34.y = c_zero;
    mVec34.z = c_z;
    mTimer1c = v2;
    return true;
#else
    return true;
#endif
}

void InterestNeckControl::enter() {
#if BOTW_GUEST_LAYOUT
    const f32 c_neg = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017d224u));
    mState24 = 0u;
    if (!(static_cast<f32>(mTimer20) < c_neg))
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
        mTimer20 = query->mVal08;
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
BOTW_EXPORT(0x029c36a4, &InterestNeckControl::leave);

InterestNeckControl* InterestNeckControl::construct(InterestNeckControl* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<InterestNeckControl*>(kOperatorNew,
                                                     static_cast<u32>(sizeof(InterestNeckControl)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017d264u);
        self->mIgnorePlayerByTimePass = gptr<const u8>::from_raw(0u);
        self->mTimer18 = 0.0f;
        self->mTimer1c = 0.0f;
        self->mTimer20 = -1.0f;
        self->mState24 = 0u;
        self->mVec28.x = 0.0f;
        self->mVec28.y = 0.0f;
        self->mVec28.z = 0.0f;
        self->mVec34.x = 0.0f;
        self->mVec34.y = 0.0f;
        self->mVec34.z = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c2ed8, &InterestNeckControl::construct);

} // namespace uking::behavior
