// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateAndReplaceAssassin.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct AssassinMtx34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(AssassinMtx34, 0x30);

struct AssassinActorView {
    BOTW_PAD(0x00, 0x1f8);
    AssassinMtx34 mMtx{};
};
BOTW_CHECK_OFFSET(AssassinActorView, mMtx, 0x1f8);

} // namespace

void CreateAndReplaceAssassin::loadParams_() { getDynamicParam(&mOffset_d, "Offset"); }

bool CreateAndReplaceAssassin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d38u, 0x10487d3cu, 0x1002d928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d908u>>(type);
}

bool CreateAndReplaceAssassin::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x0214ae5cu, this);
    return true;
}

void CreateAndReplaceAssassin::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;

    auto* created = detail::ptrOf(mCreatedActor);
    if (created == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> offset;
    const auto* off_src = detail::ptrOf(mOffset_d);
    offset->x = off_src->x;
    offset->y = off_src->y;
    offset->z = off_src->z;

    auto* actor = reinterpret_cast<AssassinActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03c6fe08u, &actor->mMtx, offset.ptr(), offset.ptr());

    actor = reinterpret_cast<AssassinActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<AssassinMtx34> mtx;
    *mtx = actor->mMtx;
    mtx->m[0][3] = static_cast<f32>(actor->mMtx.m[0][3]) + static_cast<f32>(offset->x);
    mtx->m[1][3] = static_cast<f32>(actor->mMtx.m[1][3]) + static_cast<f32>(offset->y);
    mtx->m[2][3] = static_cast<f32>(actor->mMtx.m[2][3]) + static_cast<f32>(offset->z);

    botw::abi::call<void>(0x03798c20u, created, 0u, mtx.ptr(), 0u, 0u, 0u, 0u, 0u);
    mReplaced = 1;
    botw::abi::call<void>(0x03797a04u, detail::ptrOf(mActor), 4u, 0u, 0u);
    detail::setFinished(this);
}

BOTW_EXPORT(0x0214b174, &CreateAndReplaceAssassin::init_);
BOTW_EXPORT(0x0214b19c, &CreateAndReplaceAssassin::calc_);
BOTW_EXPORT(0x0214ae08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214b348, &CreateAndReplaceAssassin::loadParams_);
BOTW_EXPORT(0x0214b78c, &CreateAndReplaceAssassin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
