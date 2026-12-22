// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct AssassinActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosZ, 0x224);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

AssassinRoot* AssassinRoot::construct(AssassinRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<AssassinRoot*>(kOperatorNew, 0x7e0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100d14e8u);
    fieldAt<be<u32>>(self, 0x1a0u) = 0u;
    for (u32 off = 0x1a4u; off <= 0x1c4u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    botw::abi::call<void>(0x033a7b98u, reinterpret_cast<u8*>(self) + 0x1ccu);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void AssassinRoot::calc_() {
    botw::abi::call<void>(0x027ba8d0u, this);
    auto* actor = reinterpret_cast<const AssassinActorPosView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = quietCopyF32(actor->mPosX);
    pos->y = quietCopyF32(actor->mPosY);
    pos->z = quietCopyF32(actor->mPosZ);
    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463578u>())) {
        if (botw::abi::call<bool>(0x029fc3b4u, mgr, pos.ptr(), 1u) &&
            botw::abi::call<bool>(0x029fc380u, mgr, pos.ptr(), 0u)) {
            botw::abi::call<void>(0x03797a04u, rawPtr(mActor), 1u, 0u, 0u);
        }
    }
}

void AssassinRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mChangeDistance_s, "ChangeDistance");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
}

void AssassinRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

void AssassinRoot::onPreDelete() {
    using AssassinActorType =
        sead::RuntimeTypeInfo::TypeNode<0x10486a90u, 0x10486a94u, 0x100d1470u>;
    if (auto* actor = dynamicCast<AssassinActorType>(rawPtr(mActor), 0xe8u)) {
        auto* target_addr = reinterpret_cast<u8*>(this) + 0x1ccu;
        if (rawPtr(fieldAt<gptr<void>>(actor, 0x53cu)) == target_addr)
            fieldAt<gptr<void>>(actor, 0x53cu) = nullptr;
    }
}

bool AssassinRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b500u, 0x1048b504u, 0x100d1480u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x100d1450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1430u>>(type);
}

bool AssassinRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x0250162c, &AssassinRoot::construct);
BOTW_EXPORT(0x025018d4, &AssassinRoot::calc_);
BOTW_EXPORT(0x02501994, &AssassinRoot::loadParams_);

BOTW_EXPORT(0x02501990, &AssassinRoot::leave_);
BOTW_EXPORT(0x02501a90, &AssassinRoot::onPreDelete);
BOTW_EXPORT(0x02501bd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02501c1c, &AssassinRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02501d18, &AssassinRoot::hasPreDeleteCb);

} // namespace uking::ai
