#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiStalGiantEnemyRoot.h"

namespace uking::ai {

namespace {

struct StalGiantPosActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(StalGiantPosActorView, mPosZ, 0x224);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

void StalGiantEnemyRoot::calc_() {
    botw::abi::call<void>(0x028f2d0cu, this);
    botw::abi::call<void>(0x0295975cu, rawPtr(mActor));
    if (botw::abi::call<bool>(0x029534d8u, rawPtr(mActor), 19u, 0u, 0u, 0u))
        return;

    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047bf14u>());
    if (!mgr)
        return;

    botw::GuestLocal<be<f32>> scale;
    *scale = 1.0f;
    if (void* sub = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::abi::call<void>(0x0344ec58u, sub, scale.ptr(), 0u);
    }

    auto* actor = reinterpret_cast<const StalGiantPosActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = quietCopyF32(actor->mPosX);
    pos->y = quietCopyF32(actor->mPosY);
    pos->z = quietCopyF32(actor->mPosZ);

    void* target = botw::abi::call<void*>(0x036f3c04u, mgr);
    botw::abi::call<void>(0x037009d8u, target, pos.ptr(), static_cast<f32>(*scale));
}

void StalGiantEnemyRoot::leave_() {
    botw::abi::call<void>(0x028f4c5cu, this);
    using StalGiantType = sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x1015e154u>;
    if (auto* giant = dynamicCast<StalGiantType>(rawPtr(mActor), 0xe8u)) {
        auto* sub = reinterpret_cast<StalGiantActorView*>(giant)->mSubObjEF0;
        for (s32 i = 0; i < 3; ++i)
            botw::abi::call<void>(0x02ae04a4u, sub, mParts[i].mLink);
    }
}

bool StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc58u, 0x1048dc5cu, 0x1015e104u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015e014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015dff4u>>(type);
}

BOTW_EXPORT(0x028f865c, &StalGiantEnemyRoot::calc_);
BOTW_EXPORT(0x028f8738, &StalGiantEnemyRoot::leave_);
BOTW_EXPORT(0x028f94cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f9514, &StalGiantEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
