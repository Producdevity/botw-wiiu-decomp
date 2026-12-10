// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExplodeReserved.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PhysicsSetView {
    BOTW_PAD(0x00, 0x24);
    be<u32> mCount;
    BOTW_PAD(0x28, 0x04);
    gptr<gptr<void>> mItems;
};
BOTW_CHECK_OFFSET(PhysicsSetView, mCount, 0x24);
BOTW_CHECK_OFFSET(PhysicsSetView, mItems, 0x2c);

struct RigidBodyParamSubView {
    BOTW_PAD(0x00, 0x240);
    u8 mSetList;
};
BOTW_CHECK_OFFSET(RigidBodyParamSubView, mSetList, 0x240);

struct ActorParamView {
    BOTW_PAD(0x00, 0x7c);
    gptr<RigidBodyParamSubView> mSub;
};
BOTW_CHECK_OFFSET(ActorParamView, mSub, 0x7c);

struct RigidBodyParamArrayView {
    BOTW_PAD(0x00, 0x90);
    be<u32> mCount;
    gptr<u8> mData;
};
BOTW_CHECK_OFFSET(RigidBodyParamArrayView, mCount, 0x90);
BOTW_CHECK_OFFSET(RigidBodyParamArrayView, mData, 0x94);

struct ExplodeActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody;
    BOTW_PAD(0xf8, 0x2a4);
    gptr<ActorParamView> mParam;
    gptr<PhysicsSetView> mPhysics;
};
BOTW_CHECK_OFFSET(ExplodeActorView, mRigidBody, 0xf4);
BOTW_CHECK_OFFSET(ExplodeActorView, mParam, 0x39c);
BOTW_CHECK_OFFSET(ExplodeActorView, mPhysics, 0x3a0);

} // namespace

bool ExplodeReserved::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885f8u, 0x104885fcu, 0x100456b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100456a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10045694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10045684u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045664u>>(type);
}

void ExplodeReserved::loadParams_() { botw::abi::tail_call<void>(0x023fe630u, this); }

void ExplodeReserved::calc_() {
    botw::abi::call<void>(0x023fe62cu, this);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x35c);
}

void ExplodeReserved::leave_() {
    botw::abi::call<void>(0x023fe894u, this);
    auto* actor = reinterpret_cast<ExplodeActorView*>(detail::ptrOf(mActor));
    void* rb = detail::ptrOf(actor->mRigidBody);
    if (rb != nullptr) {
        u32 layer = botw::abi::call<u32>(0x02c19614u);
        u32 set_idx = botw::abi::call<u32>(0x034bca80u, detail::ptrOf(actor->mPhysics), layer);
        auto* physics = detail::ptrOf(actor->mPhysics);
        void* item = nullptr;
        if (set_idx < static_cast<u32>(physics->mCount))
            item = detail::ptrOf(detail::ptrOf(physics->mItems)[set_idx]);

        botw::GuestLocal<sead::SafeString> body_name;
        botw::abi::call<void>(0x03485b3cu, rb, body_name.ptr());
        u32 body_idx = botw::abi::call<u32>(0x034a9908u, item, body_name.ptr());

        auto* param_sub = detail::ptrOf(detail::ptrOf(actor->mParam)->mSub);
        auto* arr =
            botw::abi::call<RigidBodyParamArrayView*>(0x034c8f7cu, &param_sub->mSetList, set_idx);
        u8* entry = detail::ptrOf(arr->mData);
        if (body_idx < static_cast<u32>(arr->mCount)) {
#if !BOTW_NATIVE_LAYOUT
            entry = botw::gptr<u8>::from_raw(arr->mData.raw() + body_idx * 0x338u).get();
#else
            entry += static_cast<size_t>(body_idx) * 0x338u;
#endif
        }

        u32 motion_type = botw::abi::call<u32>(0x0349bef8u, entry);
        botw::GuestLocal<be<u32>> motion_arg;
        *motion_arg = motion_type;
        u32 quality_type = botw::abi::call<u32>(0x0349bf1cu, entry);
        botw::GuestLocal<be<u32>> quality_arg;
        *quality_arg = quality_type;

        botw::abi::call<void>(0x03487618u, rb, motion_arg.ptr(), quality_arg.ptr());
        botw::abi::call<void>(0x0348cfa4u, rb, 1.0f);
        botw::abi::call<void>(0x03489294u, rb, 0u);
        actor = reinterpret_cast<ExplodeActorView*>(detail::ptrOf(mActor));
    }
    botw::abi::call<void>(0x0379c1b4u, actor, 32u, 0u);
}

BOTW_EXPORT(0x021cd734, &ExplodeReserved::calc_);
BOTW_EXPORT(0x021cd774, &ExplodeReserved::leave_);
BOTW_EXPORT(0x021cd88c, &ExplodeReserved::loadParams_);
BOTW_EXPORT(0x021cd970, &ExplodeReserved::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021cd59c, &constructActionWithPad<ExplodeReserved, 0x100456d8u, 0x023fe510u, 0x14u>);

} // namespace uking::action
