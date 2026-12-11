// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireYunBoFlagControl.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct YunBoAnchorView {
    BOTW_PAD(0x00, 0x38);
    sead::Vector3f mPos{};
};
BOTW_CHECK_OFFSET(YunBoAnchorView, mPos, 0x38);

} // namespace

bool RemainsFireYunBoFlagControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a260u, 0x1048a264u, 0x100933c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100933b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100933a4u>>(type);
}

bool RemainsFireYunBoFlagControl::init_(sead::Heap* heap) { return true; }

void RemainsFireYunBoFlagControl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    switch (static_cast<u32>(*detail::ptrOf(mRemainsFireYunBoFlagType_m))) {
    case 0:
        botw::abi::call<void>(0x02e18e24u, 1u, 0u);
        botw::abi::call<void>(0x02e18e34u, 0u, 0u);
        botw::abi::call<void>(0x02e18e44u, 0u, 0u);
        botw::abi::call<void>(0x02e18e54u, 0u, 0u);
        break;
    case 1:
        botw::abi::call<void>(0x02e18e34u, 1u, 0u);
        botw::abi::call<void>(0x02e18e24u, 0u, 0u);
        botw::abi::call<void>(0x02e18e44u, 0u, 0u);
        botw::abi::call<void>(0x02e18e54u, 0u, 0u);
        break;
    case 2:
        botw::abi::call<void>(0x02e18e44u, 1u, 0u);
        botw::abi::call<void>(0x02e18e24u, 0u, 0u);
        botw::abi::call<void>(0x02e18e34u, 0u, 0u);
        botw::abi::call<void>(0x02e18e54u, 0u, 0u);
        break;
    case 3:
        botw::abi::call<void>(0x02e18e54u, 1u, 0u);
        botw::abi::call<void>(0x02e18e24u, 0u, 0u);
        botw::abi::call<void>(0x02e18e34u, 0u, 0u);
        botw::abi::call<void>(0x02e18e44u, 0u, 0u);
        break;
    default:
        break;
    }

    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(0x100933d8u)));
    auto* anchor = botw::abi::call<const YunBoAnchorView*>(
        0x0339a630u, detail::ptrOf(mActor), key.ptr(), detail::globalPtr(0x10549fecu), 0u);
    if (anchor) {
        botw::GuestLocal<sead::Vector3f> pos{};
        pos->x = static_cast<f32>(anchor->mPos.x);
        pos->y = static_cast<f32>(anchor->mPos.y);
        pos->z = static_cast<f32>(anchor->mPos.z);
        botw::abi::call<void>(0x02e1a4e0u, pos.ptr(), 0u);
        botw::abi::call<void>(0x031380f0u, pos.ptr(), anchor);
        botw::abi::call<void>(0x02e1a500u, 0u, static_cast<f32>(pos->y) * 57.2957763671875f);
    }
    mFlags.set(Flag_Changeable);
    botw::abi::call<void>(0x030ea2ccu, this);
}

void RemainsFireYunBoFlagControl::leave_() {}

void RemainsFireYunBoFlagControl::loadParams_() {
    getMapUnitParam(&mRemainsFireYunBoFlagType_m, "RemainsFireYunBoFlagType");
}

void RemainsFireYunBoFlagControl::calc_() {}

BOTW_EXPORT(0x0237a86c, &RemainsFireYunBoFlagControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237a520, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237a574, &RemainsFireYunBoFlagControl::init_);
BOTW_EXPORT(0x0237a57c, &RemainsFireYunBoFlagControl::enter_);
BOTW_EXPORT(0x0237a748, &RemainsFireYunBoFlagControl::leave_);
BOTW_EXPORT(0x0237a74c, &RemainsFireYunBoFlagControl::loadParams_);

BOTW_EXPORT(0x0237a4b4, &constructAction<RemainsFireYunBoFlagControl, 0x1009341cu>);
BOTW_EXPORT(0x0237a744, &RemainsFireYunBoFlagControl::calc_);

} // namespace uking::action
