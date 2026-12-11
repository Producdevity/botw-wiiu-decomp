// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchStepSliderConstraint.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SliderActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
    BOTW_PAD(0xf8, 0x134);
    u8 mMtx22c[0x30]{};
    BOTW_PAD(0x25c, 0x15c);
    gptr<void> mSub3b8{};
};
BOTW_CHECK_OFFSET(SliderActorView, mRigidF4, 0xf4);
BOTW_CHECK_OFFSET(SliderActorView, mMtx22c, 0x22c);
BOTW_CHECK_OFFSET(SliderActorView, mSub3b8, 0x3b8);

struct SliderConstraintView {
    BOTW_PAD(0x00, 0x24);
    be<u16> mFlags24{};
};
BOTW_CHECK_OFFSET(SliderConstraintView, mFlags24, 0x24);

struct SliderMatrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(SliderMatrix34f, 0x30);

struct SliderConstraintParam {
    gptr<void> bodyA{};
    gptr<void> bodyB{};
    be<u32> field08{};
    be<u8> flag0c{};
    be<u8> flag0d{};
    u8 pad0e[2]{};
    be<f32> field10{};
    be<u8> flag14{};
    u8 pad15[3]{};
    be<u32> axisA[3]{};
    be<u32> axisB[3]{};
    be<u32> pivotA[3]{};
    be<u32> pivotB[3]{};
    be<u32> perpA[3]{};
    be<u32> perpB[3]{};
    be<f32> minLimit{};
    be<f32> maxLimit{};
    be<f32> friction{};
};
BOTW_CHECK_SIZE(SliderConstraintParam, 0x6c);
BOTW_CHECK_OFFSET(SliderConstraintParam, axisA, 0x18);
BOTW_CHECK_OFFSET(SliderConstraintParam, minLimit, 0x60);

} // namespace

void SwitchStepSliderConstraint::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mImpulse_s, "Impulse");
    getStaticParam(&mMinLimit_s, "MinLimit");
    getStaticParam(&mMaxLimit_s, "MaxLimit");
    getStaticParam(&mSwTh_s, "SwTh");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mOnASName_s, "OnASName");
    getStaticParam(&mOffASName_s, "OffASName");
}

bool SwitchStepSliderConstraint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab1cu, 0x1048ab20u, 0x100ae6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae6bcu>>(type);
}

bool SwitchStepSliderConstraint::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<SliderActorView*>(detail::ptrOf(mActor));
    mActorSub3b8 = actor->mSub3b8;

    auto* group_key = botw::abi::call<sead::SafeString*>(0x02c19614u);
    detail::vcallAt<void>(group_key, 0x04, 0x1c);
    auto* body_key = detail::globalPtr<sead::SafeString>(0x104c5e60u);
    detail::vcallAt<void>(body_key, 0x04, 0x1c);

    auto* body = botw::abi::call<void*>(0x037a7f44u, actor, group_key->cstr(), body_key->cstr());
    auto* body_b = detail::ptrOf(actor->mRigidF4);
    if (body == nullptr)
        return true;

    botw::abi::call<void>(0x0348e540u, body, detail::readGlobal<f32>(0x100ae708u));

    botw::GuestLocal<SliderConstraintParam> param;
    param->bodyA = body;
    param->bodyB = body_b;
    param->field08 = 0u;
    param->flag0c = 1;
    param->flag0d = 0;
    const f32 f13 = detail::readGlobal<f32>(0x100ae70cu);
    param->field10 = f13;
    param->flag14 = 1;
    for (int i = 0; i < 3; ++i) {
        const u32 ax = detail::readGlobal<u32>(0x10549ddcu + static_cast<u32>(i) * 4u);
        const u32 pv = detail::readGlobal<u32>(0x10549df4u + static_cast<u32>(i) * 4u);
        const u32 pp = detail::readGlobal<u32>(0x10549de8u + static_cast<u32>(i) * 4u);
        param->axisA[i] = ax;
        param->axisB[i] = ax;
        param->pivotA[i] = pv;
        param->pivotB[i] = pv;
        param->perpA[i] = pp;
        param->perpB[i] = pp;
    }
    param->minLimit = detail::readGlobal<f32>(0x100ae710u);
    param->maxLimit = f13;
    param->friction = detail::readGlobal<f32>(0x100ae704u);

    mConstraint = botw::abi::call<void*>(0x03462188u, param.ptr(), heap);
    return true;
}

void SwitchStepSliderConstraint::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 init_xy = detail::readGlobal<f32>(0x100ae714u);
    const f32 init_z = detail::readGlobal<f32>(0x100ae718u);
    mVec64.z = init_z;
    mVec64.y = init_xy;
    mVec64.x = init_xy;

    auto* actor = reinterpret_cast<SliderActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<SliderMatrix34f> mtx;
    botw::abi::call<void>(0x03c6fe5cu, actor->mMtx22c, mtx.ptr());

    auto* group_key = botw::abi::call<sead::SafeString*>(0x02c19614u);
    detail::vcallAt<void>(group_key, 0x04, 0x1c);
    auto* body_key = detail::globalPtr<sead::SafeString>(0x104c5e60u);
    detail::vcallAt<void>(body_key, 0x04, 0x1c);

    auto* body = botw::abi::call<void*>(0x037a7f44u, actor, group_key->cstr(), body_key->cstr());
    if (body != nullptr) {
        botw::abi::call<void>(0x03486cd4u, body, mtx.ptr(), 1);
        botw::GuestLocal<be<s32>> layer_a(8);
        botw::abi::call<void>(0x034878b0u, body, layer_a.ptr());
        botw::GuestLocal<be<s32>> layer_b(10);
        botw::abi::call<void>(0x034878b0u, body, layer_b.ptr());
        botw::abi::call<void>(0x0348cfa4u, body, detail::readGlobal<f32>(0x100ae704u));
        botw::abi::call<void>(0x03485e4cu, body);
    }

    auto* constraint = reinterpret_cast<SliderConstraintView*>(detail::ptrOf(mConstraint));
    if (constraint != nullptr && (static_cast<u16>(constraint->mFlags24) & 1u) == 0u) {
        auto* body_b = detail::ptrOf(actor->mRigidF4);
        botw::GuestLocal<sead::Vector3f> col1_a;
        botw::GuestLocal<sead::Vector3f> col1_b;
        botw::GuestLocal<sead::Vector3f> col2_a;
        botw::GuestLocal<sead::Vector3f> col2_b;
        col1_a->x = mtx->m[0][1];
        col1_a->y = mtx->m[1][1];
        col1_a->z = mtx->m[2][1];
        *col1_b.ptr() = *col1_a.ptr();
        col2_a->x = mtx->m[0][2];
        col2_a->y = mtx->m[1][2];
        col2_a->z = mtx->m[2][2];
        *col2_b.ptr() = *col2_a.ptr();
        auto* origin = detail::globalPtr<sead::Vector3f>(0x10549dd0u);
        botw::abi::call<void>(0x03462504u, constraint, origin, origin, col1_a.ptr(), col1_b.ptr(),
                              col2_a.ptr(), col2_b.ptr());
        botw::abi::call<void>(0x0346264cu, detail::ptrOf(mConstraint),
                              static_cast<f32>(*detail::ptrOf(mMinLimit_s)),
                              static_cast<f32>(*detail::ptrOf(mMaxLimit_s)));
        botw::abi::call<void>(0x03462660u, detail::ptrOf(mConstraint),
                              static_cast<f32>(*detail::ptrOf(mFriction_s)));
        if (body != nullptr && body_b != nullptr) {
            botw::abi::call<void>(0x03458b08u, detail::ptrOf(mConstraint), body, body_b);
        }
        botw::abi::call<void>(0x034583fcu, detail::ptrOf(mConstraint));
    }

    const f32 limit_span = static_cast<f32>(*detail::ptrOf(mMaxLimit_s)) -
                           static_cast<f32>(*detail::ptrOf(mMinLimit_s));
    mFlag80 = 0;
    mLimitSpan = limit_span;

    auto* group_key2 = botw::abi::call<sead::SafeString*>(0x02c19614u);
    detail::vcallAt<void>(group_key2, 0x04, 0x1c);
    detail::vcallAt<void>(body_key, 0x04, 0x1c);
    auto* body2 = botw::abi::call<void*>(0x037a7f44u, actor, group_key2->cstr(), body_key->cstr());
    if (body2 != nullptr) {
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x0348957cu, body2, pos.ptr());
        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = static_cast<f32>(pos->x) - static_cast<f32>(mVec50.x);
        diff->y = static_cast<f32>(pos->y) - static_cast<f32>(mVec50.y);
        diff->z = static_cast<f32>(pos->z) - static_cast<f32>(mVec50.z);
        mDist78 = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
    }
    detail::vcallAt<void>(this, 0x0c, 0x114);
}

void SwitchStepSliderConstraint::leave_() {
    auto* constraint = detail::ptrOf(mConstraint);
    if (constraint == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x03458474u, constraint);
}

BOTW_EXPORT(0x02417928, &SwitchStepSliderConstraint::init_);
BOTW_EXPORT(0x02417ac0, &SwitchStepSliderConstraint::enter_);
BOTW_EXPORT(0x02418378, &SwitchStepSliderConstraint::leave_);
BOTW_EXPORT(0x02418388, &SwitchStepSliderConstraint::loadParams_);

BOTW_EXPORT(0x024188b0, &SwitchStepSliderConstraint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
