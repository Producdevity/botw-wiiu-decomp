// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseMoveToTargetAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct HorseMoveBodyView {
    BOTW_PAD(0x000, 0x15c);
    sead::Vector3f mVec15c{};
    sead::Vector3f mVec168{};
    sead::Vector3f mVec174{};
    BOTW_PAD(0x180, 0x17);
    be<u8> mFlag197{};
    u8 mMutex198[0x3c]{};
    be<u32> mFlags1d4{};
    BOTW_PAD(0x1d8, 0x18);
    sead::Vector3f mVec1f0{};
    BOTW_PAD(0x1fc, 0x4c);
    be<u8> mFlag248{};
    BOTW_PAD(0x249, 0x37);
    be<f32> mFloat280{};
};
BOTW_CHECK_OFFSET(HorseMoveBodyView, mVec15c, 0x15c);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mVec168, 0x168);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mVec174, 0x174);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mFlag197, 0x197);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mMutex198, 0x198);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mFlags1d4, 0x1d4);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mVec1f0, 0x1f0);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mFlag248, 0x248);
BOTW_CHECK_OFFSET(HorseMoveBodyView, mFloat280, 0x280);

f32 getQuietNanGlobal() {
    if (detail::readGlobal<s32>(0x10485d38u) == 0) {
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
        detail::writeGlobal<s32>(0x10485d38u, 1);
    }
    return detail::readGlobal<f32>(0x10486b1cu);
}

} // namespace

bool HorseMoveToTargetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd8u, 0x10492cecu, 0x102a821cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a820cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a81fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a81ecu>>(type);
}

bool HorseMoveToTargetAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

void HorseMoveToTargetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032ca8b8u, this, params);
    (void)detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    (void)botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    auto* body = detail::vcallAt<HorseMoveBodyView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!body)
        return;
    if (detail::readBool(*detail::ptrOf(mIsCancelRequestedPathFirst_s))) {
        botw::abi::call<void>(0x030bb668u, body->mMutex198);
        body->mFlags1d4 = (static_cast<u32>(body->mFlags1d4) | 0x00010000u) & 0xffdfefffu;
        body->mFlag248 = 0;
        const f32 nan1 = getQuietNanGlobal();
        body->mVec15c.x = nan1;
        body->mVec15c.y = nan1;
        body->mVec15c.z = nan1;
        const f32 nan2 = getQuietNanGlobal();
        const f32 zero = detail::readGlobal<f32>(0x102a822cu);
        body->mVec168.x = nan2;
        body->mVec168.y = nan2;
        body->mVec168.z = nan2;
        body->mVec1f0.x = zero;
        body->mVec1f0.y = zero;
        body->mVec1f0.z = zero;
        body->mFloat280 = zero;
        body->mFlag197 = 0;
        botw::abi::call<void>(0x030bb69cu, body->mMutex198);
    }
    const auto* target = detail::ptrOf(mTargetPos_d);
    if (!target)
        return;
    const f32 tx = target->x;
    const f32 ty = target->y;
    const f32 tz = target->z;
    if (tx == tx && ty == ty && tz == tz) {
        botw::abi::call<void>(0x034676b4u, body, target);
        botw::abi::call<void>(0x030bb668u, body->mMutex198);
        const f32 n1 = getQuietNanGlobal();
        body->mVec15c.x = n1;
        body->mVec15c.y = n1;
        body->mVec15c.z = n1;
        const f32 n2 = getQuietNanGlobal();
        body->mVec168.x = n2;
        body->mVec168.y = n2;
        body->mVec168.z = n2;
        const f32 n3 = getQuietNanGlobal();
        body->mVec174.x = n3;
        body->mVec174.y = n3;
        body->mVec174.z = n3;
        botw::abi::call<void>(0x030bb69cu, body->mMutex198);
    }
}

void HorseMoveToTargetAction::calc_() { botw::abi::tail_call<void>(0x032ca9bcu, this); }
void HorseMoveToTargetAction::leave_() { botw::abi::tail_call<void>(0x032cbc00u, this); }

void HorseMoveToTargetAction::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this);
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032ca228, &HorseMoveToTargetAction::loadParams_);
BOTW_EXPORT(0x032ca014, &HorseMoveToTargetAction::init_);
BOTW_EXPORT(0x032ca018, &HorseMoveToTargetAction::enter_);
BOTW_EXPORT(0x032ca220, &HorseMoveToTargetAction::calc_);
BOTW_EXPORT(0x032ca224, &HorseMoveToTargetAction::leave_);
BOTW_EXPORT(0x032ca67c, &HorseMoveToTargetAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032ca778, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x032c9fa4,
            &constructActionWithPad<HorseMoveToTargetAction, 0x102a8260u, 0x032ca7ccu, 0x30u>);

} // namespace uking::action
