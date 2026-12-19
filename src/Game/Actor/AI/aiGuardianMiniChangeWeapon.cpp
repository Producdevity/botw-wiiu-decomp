// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniChangeWeapon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct GuardianMiniWeaponNeckTask {
    be<u32> mActorSubAddr;
    be<u32> mPriority;
    u8 mFlag8;
    BOTW_PAD(0x9, 0x3);
    be<u32> mVtable;
    be<u32> mVec[3];
    be<f32> mAngle;
    u8 mFlag20;
    BOTW_PAD(0x21, 0x3);
    be<u32> mTail;
};
BOTW_CHECK_SIZE(GuardianMiniWeaponNeckTask, 0x28);
BOTW_CHECK_OFFSET(GuardianMiniWeaponNeckTask, mVtable, 0xc);
BOTW_CHECK_OFFSET(GuardianMiniWeaponNeckTask, mVec, 0x10);
BOTW_CHECK_OFFSET(GuardianMiniWeaponNeckTask, mAngle, 0x1c);
BOTW_CHECK_OFFSET(GuardianMiniWeaponNeckTask, mFlag20, 0x20);
BOTW_CHECK_OFFSET(GuardianMiniWeaponNeckTask, mTail, 0x24);

struct DefaultVec3Raw {
    be<u32> v[3];
};

} // namespace

GuardianMiniChangeWeapon* GuardianMiniChangeWeapon::construct(GuardianMiniChangeWeapon* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GuardianMiniChangeWeapon*>(kOperatorNew, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10109904u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    for (u32 off = 0x28u; off <= 0x38u; off += 8u) {
        fieldAt<gptr<const void>>(self, off) = gptr<const void>::from_raw(0x10263a00u);
        fieldAt<gptr<const void>>(self, off + 4u) = gptr<const void>::from_raw(0x10263910u);
    }

    for (u32 off = 0x40u; off <= 0x4cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x10109780u;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x101098dcu;

    fieldAt<be<u32>>(self, 0x78u) = 0x101097b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x58u);
    fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x6cu) = 0u;
    fieldAt<be<u32>>(self, 0x70u) = 0u;
    fieldAt<u8>(self, 0x74u) = 0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x101ace58u;

    fieldAt<sead::Vector3f>(self, 0x7cu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(self, 0x88u) = botw::global_at<be<u32>, 0x10109808u>();
    fieldAt<u8>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool GuardianMiniChangeWeapon::init_(sead::Heap* heap) {
    auto* task = botw::abi::call<GuardianMiniWeaponNeckTask*>(0x0308e5a0u, 40u, heap, 4u);
    if (task != nullptr) {
#if BOTW_GUEST_LAYOUT
        task->mActorSubAddr = mActor.raw() + 0x3d4u;
#else
        task->mActorSubAddr = 0u;
#endif
        task->mFlag8 = 0u;
        task->mPriority = 0x08000021u;
        task->mVtable = 0x101097f0u;
        const auto& defVec = botw::global_at<DefaultVec3Raw, 0x10549dd0u>();
        task->mVec[0] = defVec.v[0];
        task->mVec[1] = defVec.v[1];
        task->mVec[2] = defVec.v[2];
        task->mAngle = 0.0f;
        task->mFlag20 = 0u;
        task->mTail = 0u;
    }
    mNeckRotTask = task;
    return task != nullptr;
}

bool GuardianMiniChangeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4a0u, 0x1048c49cu, 0x101097a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109760u>>(type);
}

void GuardianMiniChangeWeapon::loadParams_() {
    getStaticParam(&mRotValue_s, "RotValue");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mDamageNodeName_s, "DamageNodeName");
    getStaticParam(&mDamageASName_s, "DamageASName");
}

bool GuardianMiniChangeWeapon::isChangeable() const { return false; }

BOTW_EXPORT(0x02688a88, &GuardianMiniChangeWeapon::construct);
BOTW_EXPORT(0x02688e48, &GuardianMiniChangeWeapon::init_);
BOTW_EXPORT(0x02689e78, &GuardianMiniChangeWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02689b18, &GuardianMiniChangeWeapon::loadParams_);

BOTW_EXPORT(0x02689f34, &GuardianMiniChangeWeapon::isChangeable);

} // namespace uking::ai
