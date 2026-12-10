// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCarried.h"

#include "Game/Actor/Action/actionCommon.h"

#include <cstring>

namespace uking::action {

namespace {

struct CarriedActorView {
    BOTW_PAD(0x00, 0x1f8);
    be<u32> mMtxWords[12];
    BOTW_PAD(0x228, 0x13c);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CarriedActorView, mMtxWords, 0x1f8);
BOTW_CHECK_OFFSET(CarriedActorView, mFlags, 0x364);

struct CarriedSubView {
    BOTW_PAD(0x00, 0x9c);
    sead::Vector3f mOffset;
    BOTW_PAD(0xa8, 0x64);
    be<f32> mScale;
};
BOTW_CHECK_OFFSET(CarriedSubView, mOffset, 0x9c);
BOTW_CHECK_OFFSET(CarriedSubView, mScale, 0x10c);

struct RawMatrix34 {
    be<u32> m[12];
};

} // namespace

void Carried::loadParams_() {
    getStaticParam(&mBindType_s, "BindType");
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsCreateItem_s, "IsCreateItem");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mIsOnBaseLink_s, "IsOnBaseLink");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

bool Carried::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x100293e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100293c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100293b0u>>(type);
}

bool Carried::hasUpdateForPreDeleteCb() { return true; }

bool Carried::init_(sead::Heap* heap) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsUseConstraint_s), 0x0);
    if (val_1 == 0) {
        return true;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b1b0a0u, detail::fieldPtr(this, 0xa8), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void Carried::leave_() {
    auto* actor = reinterpret_cast<CarriedActorView*>(detail::ptrOf(mActor));
    actor->mFlags = static_cast<u32>(actor->mFlags) & ~0x4000u;

    const u8 use_constraint = *reinterpret_cast<const u8*>(detail::ptrOf(mIsUseConstraint_s));
    if (use_constraint != 0) {
        botw::abi::call<void>(0x02b1b658u, mConstraint);
        botw::abi::call<void>(0x02b1b4c4u, mConstraint);
    }
    botw::abi::call<void>(0x02b16ab8u, mConstraint);

    botw::GuestLocal<RawMatrix34> mtx_copy;
    std::memcpy(mtx_copy.ptr(), actor->mMtxWords, sizeof(RawMatrix34));

    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x02b75228u, actor, pos.ptr());

    const u32 bind_arg = detail::vcallAt<u32>(this, 0x0c, 0x114);
    botw::abi::call<void>(0x0379884cu, actor, bind_arg);

    botw::GuestLocal<RawMatrix34> mtx_arg;
    std::memcpy(mtx_arg.ptr(), mtx_copy.ptr(), sizeof(RawMatrix34));
    botw::GuestLocal<sead::Vector3f> pos_arg;
    std::memcpy(pos_arg.ptr(), pos.ptr(), sizeof(sead::Vector3f));

    const u8 recover_axis = *reinterpret_cast<const u8*>(detail::ptrOf(mIsRecoverCharCtrlAxis_s));
    botw::abi::call<void>(0x02b15a74u, mConstraint, mtx_arg.ptr(), pos_arg.ptr(),
                          static_cast<u32>(recover_axis));

    botw::abi::call<void>(0x02b74ac8u, actor);
    botw::abi::call<void>(0x02b74adcu, actor);

    auto* sub = detail::vcallAt<CarriedSubView*>(actor, 0xe8, 0x324);
    if (sub != nullptr) {
        const f32 saved_scale = static_cast<f32>(sub->mScale);
        sub->mOffset.x = 0.0f;
        sub->mOffset.y = 0.0f;
        sub->mOffset.z = 0.0f;
        botw::abi::call<void>(0x02b665f8u, actor, saved_scale);
        sub->mScale = 1.0f;
    }
}

BOTW_EXPORT(0x02132984, &Carried::init_);
BOTW_EXPORT(0x021333d0, &Carried::leave_);
BOTW_EXPORT(0x02133554, &Carried::loadParams_);

BOTW_EXPORT(0x02133c50, &Carried::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02133d14, &Carried::hasUpdateForPreDeleteCb);

} // namespace uking::action
