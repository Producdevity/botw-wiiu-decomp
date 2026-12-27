// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddRigidBody.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct AddRigidBodyActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(AddRigidBodyActorView, mPhysics, 0x3a0);

struct AddRigidBodyPhysicsView {
    BOTW_PAD(0x00, 0x50);
    gptr<void> mSub50{};
};
BOTW_CHECK_OFFSET(AddRigidBodyPhysicsView, mSub50, 0x50);

struct AddRigidBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mBodies{};
};
BOTW_CHECK_OFFSET(AddRigidBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(AddRigidBodyListView, mBodies, 0x14);

} // namespace

bool AddRigidBody::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048728cu, 0x10487290u, 0x10015204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100151f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100151e4u>>(type);
}

bool AddRigidBody::init_(sead::Heap* heap) { return true; }

void AddRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {}

void AddRigidBody::calc_() {
    mFlags.set(Flag_Changeable);
    auto* actor = reinterpret_cast<AddRigidBodyActorView*>(detail::ptrOf(mActor));
    auto* physics = reinterpret_cast<AddRigidBodyPhysicsView*>(detail::ptrOf(actor->mPhysics));
    if (!physics)
        return;
    if (void* sub = detail::ptrOf(physics->mSub50); sub != nullptr)
        botw::abi::call<void>(0x0344a064u, sub);
    void* key = botw::abi::call<void*>(0x02c19614u);
    auto* list = botw::abi::call<AddRigidBodyListView*>(0x034bcbbcu, physics, key);
    if (!list)
        return;
    if (!detail::readBool(*detail::ptrOf(mResetLayer_s))) {
        botw::abi::call<void>(0x034a9ae0u, list);
        return;
    }
    for (s32 i = 0; i < static_cast<s32>(list->mCount); ++i) {
        void* body = nullptr;
        if (static_cast<u32>(i) < static_cast<u32>(list->mCount))
            body = detail::ptrOf(detail::ptrOf(list->mBodies)[i]);
        if (body)
            botw::abi::call<void>(0x034c1264u, physics, body);
    }
}

void AddRigidBody::leave_() {}

void AddRigidBody::loadParams_() { getStaticParam(&mResetLayer_s, "ResetLayer"); }

BOTW_EXPORT(0x020b4ee8, &AddRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b4c5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b4cb0, &AddRigidBody::init_);
BOTW_EXPORT(0x020b4cb8, &AddRigidBody::enter_);
BOTW_EXPORT(0x020b4cbc, &AddRigidBody::calc_);
BOTW_EXPORT(0x020b4dc4, &AddRigidBody::leave_);
BOTW_EXPORT(0x020b4dc8, &AddRigidBody::loadParams_);

BOTW_EXPORT(0x020b4bf0, &constructAction<AddRigidBody, 0x10015228u>);

} // namespace uking::action
