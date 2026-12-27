// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemoveRigidBody.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct RemoveRigidBodyActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(RemoveRigidBodyActorView, mPhysics, 0x3a0);

struct RemoveRigidBodyPhysicsView {
    BOTW_PAD(0x00, 0x50);
    gptr<void> mSub50{};
};
BOTW_CHECK_OFFSET(RemoveRigidBodyPhysicsView, mSub50, 0x50);

struct RemoveRigidBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mBodies{};
};
BOTW_CHECK_OFFSET(RemoveRigidBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(RemoveRigidBodyListView, mBodies, 0x14);

} // namespace

bool RemoveRigidBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2c0u, 0x1048a2c4u, 0x100946fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100946ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100946dcu>>(type);
}

bool RemoveRigidBody::init_(sead::Heap* heap) { return true; }

void RemoveRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* actor = reinterpret_cast<RemoveRigidBodyActorView*>(detail::ptrOf(mActor));
    auto* physics = reinterpret_cast<RemoveRigidBodyPhysicsView*>(detail::ptrOf(actor->mPhysics));
    if (!physics)
        return;
    if (void* sub = detail::ptrOf(physics->mSub50); sub != nullptr)
        botw::abi::call<void>(0x0344a078u, sub);
    void* key = botw::abi::call<void*>(0x02c19614u);
    auto* list = botw::abi::call<RemoveRigidBodyListView*>(0x034bcbbcu, physics, key);
    if (!list)
        return;
    if (!detail::readBool(*detail::ptrOf(mChangeLayer_s))) {
        botw::abi::call<void>(0x034a9b38u, list);
        return;
    }
    for (s32 i = 0; i < static_cast<s32>(list->mCount); ++i) {
        void* body = nullptr;
        if (static_cast<u32>(i) < static_cast<u32>(list->mCount))
            body = detail::ptrOf(detail::ptrOf(list->mBodies)[i]);
        if (body) {
            botw::GuestLocal<be<s32>> layer(19);
            botw::abi::call<void>(0x03487360u, body, layer.ptr());
        }
    }
}

void RemoveRigidBody::leave_() {}

void RemoveRigidBody::loadParams_() { getStaticParam(&mChangeLayer_s, "ChangeLayer"); }

void RemoveRigidBody::calc_() {}

BOTW_EXPORT(0x02383b58, &RemoveRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023838c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02383918, &RemoveRigidBody::init_);
BOTW_EXPORT(0x02383920, &RemoveRigidBody::enter_);
BOTW_EXPORT(0x02383a34, &RemoveRigidBody::leave_);
BOTW_EXPORT(0x02383a38, &RemoveRigidBody::loadParams_);

BOTW_EXPORT(0x02383858, &constructAction<RemoveRigidBody, 0x10094720u>);
BOTW_EXPORT(0x02383a30, &RemoveRigidBody::calc_);

} // namespace uking::action
