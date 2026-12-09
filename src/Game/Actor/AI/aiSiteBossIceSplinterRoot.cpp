// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossIceSplinterRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorExtTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x10155c8cu>;

} // namespace

bool SiteBossIceSplinterRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x0263e43cu, this, heap))
        return false;

    if (void* actor_ext = dynamicCast<ActorExtTypeNode>(rawPtr(mActor), 0xE8u))
        fieldAt<gptr<void>>(actor_ext, 0x70C) = &fieldAt<u8>(this, 0x1A4);

    botw::abi::call<void>(0x037ad824u, rawPtr(mActor), 64);
    fieldAt<be<f32>>(this, 0x17C) = 0.0f;
    return true;
}

void SiteBossIceSplinterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0263e6fcu, this, params);
    fieldAt<be<bool>>(this, 0x164) = false;
    fieldAt<be<f32>>(this, 0x17C) = 0.0f;
    fieldAt<be<bool>>(this, 0x160) = false;
    fieldAt<be<bool>>(this, 0x162) = false;
    fieldAt<be<bool>>(this, 0x161) = false;
    fieldAt<be<bool>>(this, 0x163) = false;
    fieldAt<be<f32>>(this, 0x174) = 0.0f;
    fieldAt<be<f32>>(this, 0x178) = *fieldAt<gptr<const be<f32>>>(this, 0x24);
    botw::abi::call<void>(0x037afdc0u, rawPtr(mActor), 128);

    auto* actor = rawPtr(mActor);
    if (void* obj = rawPtr(fieldAt<gptr<void>>(actor, 0x330))) {
        void* target = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(obj, 0x1C)) != 0u)
            target = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(obj, 0x24)), 0x00));
        fieldAt<be<u8>>(target, 0x12) = static_cast<u8>(fieldAt<be<u8>>(target, 0x12)) | 32u;
        actor = rawPtr(mActor);
    }

    if (void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xF4))) {
        botw::GuestLocal<be<s32>> val(19);
        botw::abi::call<void>(0x03487360u, phys, val.ptr());
    }

    fieldAt<be<f32>>(this, 0x168) = 3.1415927410125732f;
    fieldAt<be<f32>>(this, 0x170) = 0.05999999865889549f;
    fieldAt<be<f32>>(this, 0x16C) = 3.1415927410125732f;

    const auto& vec = botw::global_at<sead::Vector3f, 0x10549e00u>();
    fieldAt<be<f32>>(this, 0x18C) = vec.x;
    fieldAt<be<f32>>(this, 0x190) = vec.y;
    fieldAt<be<f32>>(this, 0x194) = vec.z;

    botw::GuestLocal<sead::Vector3f> rot_speed;
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(this, 0x0Cu);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x11Cu);
    botw::abi::call<void>(fn, rot_speed.ptr(), this);
#endif
    fieldAt<be<f32>>(this, 0x180) = rot_speed->x;
    fieldAt<be<f32>>(this, 0x184) = rot_speed->y;
    fieldAt<be<f32>>(this, 0x188) = rot_speed->z;
}

void SiteBossIceSplinterRoot::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this);
    getStaticParam(&mReflectAtkPower_s, "ReflectAtkPower");
    getStaticParam(&mChaseAngleMin_s, "ChaseAngleMin");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mBindNodeName0_s, "BindNodeName0");
    getStaticParam(&mBindNodeName1_s, "BindNodeName1");
    getStaticParam(&mChaseParentNode_s, "ChaseParentNode");
    getStaticParam(&mBindOffset0_s, "BindOffset0");
    getStaticParam(&mBindOffset1_s, "BindOffset1");
    getStaticParam(&mBindOffset2_s, "BindOffset2");
    getStaticParam(&mBindOffset3_s, "BindOffset3");
    getStaticParam(&mBindOffset4_s, "BindOffset4");
    getStaticParam(&mBindOffset5_s, "BindOffset5");
    getStaticParam(&mBindOffset6_s, "BindOffset6");
    getStaticParam(&mBindOffset7_s, "BindOffset7");
    getStaticParam(&mBindOffset8_s, "BindOffset8");
    getStaticParam(&mRotateSpeedAtHit_s, "RotateSpeedAtHit");
    getStaticParam(&mRotateSpeedAtFall_s, "RotateSpeedAtFall");
    getMapUnitParam(&mCount_m, "Count");
}

void SiteBossIceSplinterRoot::leave_() { botw::abi::call<void>(0x02640d08u, this); }

bool SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db04u, 0x1048db00u, 0x10155c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x10155c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10155c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155c3cu>>(type);
}

BOTW_EXPORT(0x028b30d4, &SiteBossIceSplinterRoot::init_);
BOTW_EXPORT(0x028b31ac, &SiteBossIceSplinterRoot::enter_);
BOTW_EXPORT(0x028b4218, &SiteBossIceSplinterRoot::loadParams_);
BOTW_EXPORT(0x028b3080, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263e390u>);
BOTW_EXPORT(0x028b4214, &SiteBossIceSplinterRoot::leave_);
BOTW_EXPORT(0x028b6260, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b6350, &SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
