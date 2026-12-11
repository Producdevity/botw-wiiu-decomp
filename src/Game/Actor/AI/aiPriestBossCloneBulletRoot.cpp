#include "Game/Actor/AI/aiPriestBossCloneBulletRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct CloneBulletActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mPhysics{};
    BOTW_PAD(0xf8, 0x26c);
    be<u32> mFlags364{};
};
BOTW_CHECK_OFFSET(CloneBulletActorView, mPhysics, 0xf4);
BOTW_CHECK_OFFSET(CloneBulletActorView, mFlags364, 0x364);

} // namespace

bool PriestBossCloneBulletRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossCloneBulletRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));
    aiChangeChildRaw(this, rodataStr<0x1013cde4u>("\345\276\205\346\251\237"));
    mField28 = 360.0f;
    mField30 = -1.0f;
    mField2C = 360.0f;
    mFlag5C = 0u;
    botw::abi::call<void>(0x0378da14u, mSubobject40);
    virtualCallThis<void>(this, 0x60u, 2u, mSubobject40);
    mFlagBC = 0u;
    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    if (void* phys = rawPtr(actor->mPhysics)) {
        botw::GuestLocal<be<u32>> layer(14u);
        const u32 mask = botw::abi::call<u32>(0x034b9fb0u, 0u, layer.ptr());
        const u32 handle = botw::abi::call<u32>(0x03487148u, phys);
        botw::GuestLocal<be<u32>> handle_local(handle);
        botw::abi::call<void>(0x034877bcu, phys, handle_local.ptr(), mask);
        botw::abi::call<void>(0x03489294u, phys, 0u);
    }
    if (void* body = botw::abi::call<void*>(0x03798e3cu, rawPtr(mActor))) {
        const void* vec = &botw::global_at<u8, 0x10549dd0u>();
        constexpr f32 kEps = 1.1920928955078125e-07f;
        botw::abi::call<void>(0x03489708u, body, vec, kEps);
        botw::abi::call<void>(0x03489868u, body, vec, kEps);
    }
    auto* actor2 = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    actor2->mFlags364 = static_cast<u32>(actor2->mFlags364) & ~0x20u;
}

void PriestBossCloneBulletRoot::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d31cu, 0x1048d318u, 0x1013cdb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013cd44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013cd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013cd24u>>(type);
}

BOTW_EXPORT(0x028135bc, &PriestBossCloneBulletRoot::init_);
BOTW_EXPORT(0x028135c0, &PriestBossCloneBulletRoot::enter_);
BOTW_EXPORT(0x028145a4, &PriestBossCloneBulletRoot::leave_);
BOTW_EXPORT(0x0281499c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028149d8, &aiPostLeave);
BOTW_EXPORT(0x02814a40, &PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
