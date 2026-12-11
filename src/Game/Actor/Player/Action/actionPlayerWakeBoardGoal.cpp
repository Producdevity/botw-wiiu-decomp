// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardGoal.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WakeBoardGoalPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel{};
    BOTW_PAD(0x398, 0x8dc - 0x398);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
};
BOTW_CHECK_OFFSET(WakeBoardGoalPlayerView, mModel, 0x394);
BOTW_CHECK_OFFSET(WakeBoardGoalPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(WakeBoardGoalPlayerView, mFlags8e0, 0x8e0);

struct RawSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(RawSafeString, 0x08);

} // namespace

void PlayerWakeBoardGoal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<WakeBoardGoalPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00800000u;
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00020000u;
    detail::vcallAt<void>(&mASName_d, 0x04, 0x1c);
    botw::GuestLocal<RawSafeString> str;
    str->mStringTop = mASName_d.cstr();
    str->mVptr = 0x10263910u;
    botw::abi::call<void>(0x0370e148u, detail::ptrOf(player->mModel), str.ptr(),
                          detail::readGlobal<f32>(0x101dcb08u));
}

bool PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b0u, 0x10491154u, 0x101dcaf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dcae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcab8u>>(type);
}

void PlayerWakeBoardGoal::loadParams_() { getDynamicParam(&mASName_d, "ASName"); }

void PlayerWakeBoardGoal::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x10b);
    if ((val_2 & 2u) == 0u) {
        return;
    }
    botw::abi::tail_call<void>(0x0370e02cu, val_1);
}

BOTW_EXPORT(0x02cf4088, &PlayerWakeBoardGoal::enter_);
BOTW_EXPORT(0x02cf4408, &PlayerWakeBoardGoal::leave_);
BOTW_EXPORT(0x02cf4428, &PlayerWakeBoardGoal::loadParams_);
BOTW_EXPORT(0x02cf4a0c, &PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf4b4c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
