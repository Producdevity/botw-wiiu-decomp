// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLToPosAndResetGimmick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerRefView {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(PlayerRefView, 0x0c);

struct LocalFixedString128 {
    gptr<char> mStringTop{};
    be<u32> mVtable{};
    be<s32> mBufferSize{};
    char mBuffer[128]{};
};
BOTW_CHECK_SIZE(LocalFixedString128, 0x8c);

void initFixedString128(LocalFixedString128* s) {
    s->mStringTop = s->mBuffer;
    s->mVtable = 0x10263950u;
    s->mBufferSize = 128;
    botw::abi::call<void>(0x030b0fbcu, s);
    *detail::ptrOf(s->mStringTop) = static_cast<char>(detail::readGlobal<u8>(0x10263a00u));
    s->mVtable = 0x100b9b68u;
}

} // namespace

void WarpPLToPosAndResetGimmick::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<PlayerRefView> player_ref;
    player_ref->mFlag8 = 0;
    player_ref->mPtr4 = nullptr;
    player_ref->mFlag0 = 0;
    botw::abi::call<void>(0x02d41c94u, player_ref.ptr());

    botw::GuestLocal<sead::Vector3f> rot;
    const f32 zero = detail::readGlobal<f32>(0x100b9ba0u);
    rot->x = zero;
    rot->y = static_cast<f32>(*detail::ptrOf(mRotationY_d));
    rot->z = zero;

    botw::GuestLocal<be<u32>> opt0;
    *opt0 = 0u;
    botw::GuestLocal<be<s32>> opt1;
    *opt1 = static_cast<s32>(*detail::ptrOf(mSystemResetOption_d));

    void* player = botw::abi::call<void*>(0x030e85ccu, player_ref.ptr());
    void* mgr = detail::readGlobalPtr(0x10463ee8u);
    if (botw::abi::call<u32>(0x02c585b8u, mgr, opt0.ptr(), opt1.ptr(),
                             detail::ptrOf(mDestination_d), rot.ptr(), player,
                             &mAdditionalResetActor_d, 0u) == 0) {
        botw::GuestLocal<LocalFixedString128> str1;
        initFixedString128(str1.ptr());
        botw::GuestLocal<LocalFixedString128> str2;
        initFixedString128(str2.ptr());
        botw::abi::call<void>(0x031f6aa0u, detail::ptrOf(mActor), str1.ptr(), str2.ptr());
        botw::abi::call<void>(0x030ea2e0u, this);
    }
    botw::abi::call<void>(0x031f9d70u, player_ref.ptr(), 2u);
}

void WarpPLToPosAndResetGimmick::loadParams_() {
    getDynamicParam(&mRotationY_d, "RotationY");
    getDynamicParam(&mDestination_d, "Destination");
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

bool WarpPLToPosAndResetGimmick::init_(sead::Heap* heap) { return true; }

void WarpPLToPosAndResetGimmick::leave_() {}

bool WarpPLToPosAndResetGimmick::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aedcu, 0x1048aee0u, 0x100b9b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9b08u>>(type);
}

void WarpPLToPosAndResetGimmick::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10463ee8u);
    u32 res_4 = botw::abi::call<u32>(0x02c581dcu, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02453a04, &WarpPLToPosAndResetGimmick::enter_);
BOTW_EXPORT(0x02453b4c, &WarpPLToPosAndResetGimmick::calc_);
BOTW_EXPORT(0x02453bc8, &WarpPLToPosAndResetGimmick::loadParams_);

BOTW_EXPORT(0x024539a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024539fc, &WarpPLToPosAndResetGimmick::init_);
BOTW_EXPORT(0x02453bc4, &WarpPLToPosAndResetGimmick::leave_);
BOTW_EXPORT(0x02454c50, &WarpPLToPosAndResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
