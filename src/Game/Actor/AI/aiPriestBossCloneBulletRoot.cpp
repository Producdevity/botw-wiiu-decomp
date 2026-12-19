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

PriestBossCloneBulletRoot* PriestBossCloneBulletRoot::construct(PriestBossCloneBulletRoot* self,
                                                                const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossCloneBulletRoot*>(kOperatorNew, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013ce38u);

    fieldAt<be<u32>>(self, 0x24u) = 0u;
    const u32 val_cdd4 = static_cast<u32>(botw::global_at<be<u32>, 0x1013cdd4u>());
    fieldAt<be<u32>>(self, 0x28u) = val_cdd4;
    fieldAt<be<u32>>(self, 0x2cu) = val_cdd4;
    fieldAt<be<u32>>(self, 0x30u) = val_cdd4;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x34u);

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x40u);
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x5cu) = 0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x101ad590u;

    fieldAt<be<u32>>(self, 0x64u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x74u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x94u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x98u) = 0x080000d5u;
    fieldAt<u8>(self, 0x9cu) = 0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x1013cd9cu;
    fieldAt<be<u32>>(self, 0xa4u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    fieldAt<u8>(self, 0xb4u) = 0u;
    fieldAt<be<u32>>(self, 0xb8u) = 0u;

    fieldAt<u8>(self, 0xbcu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

BOTW_EXPORT(0x0281326c, &PriestBossCloneBulletRoot::construct);
BOTW_EXPORT(0x028135bc, &PriestBossCloneBulletRoot::init_);
BOTW_EXPORT(0x028135c0, &PriestBossCloneBulletRoot::enter_);
BOTW_EXPORT(0x028145a4, &PriestBossCloneBulletRoot::leave_);
BOTW_EXPORT(0x0281499c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028149d8, &aiPostLeave);
BOTW_EXPORT(0x02814a40, &PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
