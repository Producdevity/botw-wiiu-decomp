// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitThrowOffAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {
struct AttentionClientView {
    BOTW_PAD(0x000, 0x100);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(AttentionClientView, mFlags, 0x100);

struct HorseWaitThrowOffActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<void> mASList;
};
BOTW_CHECK_OFFSET(HorseWaitThrowOffActorView, mASList, 0x394);
} // namespace

bool HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe00u, 0x10492d14u, 0x102a9950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a9940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9930u>>(type);
}

bool HorseWaitThrowOffAction::init_(sead::Heap* heap) { return true; }

void HorseWaitThrowOffAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::readBool(*detail::ptrOf(mSetRideAttentionInvalid_s))) {
        if (auto* attn =
                detail::vcallAt<AttentionClientView*>(detail::ptrOf(mActor), 0xe8, 0x41c)) {
            botw::abi::call<void>(0x0331e314u, &attn->mFlags);
            attn->mFlags = 0x200u;
        }
    }
    const auto* actor = reinterpret_cast<const HorseWaitThrowOffActorView*>(detail::ptrOf(mActor));
    const auto* cur_name =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(actor->mASList), 0, 0);
    detail::vcallAt<void>(cur_name, 0x04, 0x1c);
    detail::vcallAt<void>(cur_name, 0x04, 0x1c);
    const auto* target_name = detail::globalPtr<const sead::SafeString>(0x1054d5e8u);
    detail::vcallAt<void>(target_name, 0x04, 0x1c);

    const char* s1 = cur_name->cstr();
    const char* s2 = target_name->cstr();
    if (s1 == s2) {
        detail::setFinished(this);
        return;
    }
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(s1[i]);
        const u8 c2 = static_cast<u8>(s2[i]);
        if (c1 != c2)
            return;
        if (c1 == term) {
            detail::setFinished(this);
            return;
        }
    }
}

void HorseWaitThrowOffAction::leave_() {
    const auto* flag = reinterpret_cast<const be<u8>*>(detail::ptrOf(mSetRideAttentionInvalid_s));
    if (static_cast<u8>(*flag) == 0u)
        return;

    auto* attn = detail::vcallAt<AttentionClientView*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (attn == nullptr)
        return;

    botw::abi::call<void>(0x0331e264u, &attn->mFlags);
    attn->mFlags = static_cast<u32>(attn->mFlags) & ~0x200u;
}

void HorseWaitThrowOffAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mSetRideAttentionInvalid_s, "SetRideAttentionInvalid");
}

BOTW_EXPORT(0x032d5c1c, &HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d572c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d5780, &HorseWaitThrowOffAction::init_);
BOTW_EXPORT(0x032d5788, &HorseWaitThrowOffAction::enter_);
BOTW_EXPORT(0x032d5a54, &HorseWaitThrowOffAction::leave_);
BOTW_EXPORT(0x032d5ac8, &HorseWaitThrowOffAction::loadParams_);

BOTW_EXPORT(0x032d56bc, &constructAction<HorseWaitThrowOffAction, 0x102a999cu>);

} // namespace uking::action
