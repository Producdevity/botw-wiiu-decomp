// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3Fill(void* base, u32 offset, u32 val) {
    fieldAt<be<u32>>(base, offset) = val;
    fieldAt<be<u32>>(base, offset + 4u) = val;
    fieldAt<be<u32>>(base, offset + 8u) = val;
}
#endif

} // namespace

NPCRoot* NPCRoot::construct(NPCRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCRoot*>(kOperatorNew, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101313c8u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    initSafeString(self, 0x28u);
    initSafeString(self, 0x30u);
    fieldAt<be<u32>>(self, 0x38u) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x54u, 3u, 0x48u, 0x027c031cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x12cu);

    const u32 val_0f90 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f90u>());
    const u32 val_0f94 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
    initVec3Fill(self, 0x138u, val_0f90);
    initVec3Fill(self, 0x144u, val_0f90);
    initVec3Fill(self, 0x150u, val_0f94);
    fieldAt<sead::Vector3f>(self, 0x15cu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();

    fieldAt<be<u32>>(self, 0x174u) = 0u;
    fieldAt<u8>(self, 0x178u) = 0u;
    fieldAt<u8>(self, 0x179u) = 0u;
    fieldAt<u8>(self, 0x17au) = 0u;
    fieldAt<u8>(self, 0x17bu) = 0u;
    fieldAt<u8>(self, 0x17cu) = 1u;
    fieldAt<be<u32>>(self, 0x18cu) = 0u;

    fieldAt<be<u32>>(self, 0x190u) = 0x10130d8cu;
    fieldAt<be<u32>>(self, 0x194u) = botw::host_to_guest(self);
    fieldAt<be<u16>>(self, 0x198u) = 0u;
    fieldAt<be<s16>>(self, 0x19au) = -1;
    fieldAt<be<u32>>(self, 0x19cu) = 0x027bdd68u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCRoot::onPreDelete() { botw::abi::call<void>(0x02b4199cu, rawPtr(mActor)); }

void NPCRoot::loadParams_() {
    getStaticParam(&mReleaseInterest2Time_s, "ReleaseInterest2Time");
    getStaticParam(&mPlayerHitVelocity_s, "PlayerHitVelocity");
    getStaticParam(&mStaggerUpperASName_s, "StaggerUpperASName");
    getStaticParam(&mStaggerUpperRunASName_s, "StaggerUpperRunASName");
}

bool NPCRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10130cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10130cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130bd4u>>(type);
}

bool NPCRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027b80bc, &NPCRoot::construct);
BOTW_EXPORT(0x027bdaac, &NPCRoot::loadParams_);

BOTW_EXPORT(0x027c0098, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c0260, &NPCRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027c04cc, &NPCRoot::hasPreDeleteCb);

BOTW_EXPORT(0x027bdd60, &NPCRoot::onPreDelete);

} // namespace uking::ai
