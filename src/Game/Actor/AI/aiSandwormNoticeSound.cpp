// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormNoticeSound.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

SandwormNoticeSound* SandwormNoticeSound::construct(SandwormNoticeSound* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SandwormNoticeSound*>(kOperatorNew, 0x74u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014d910u);
    for (u32 off = 0x20u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    const f32 zero_val = static_cast<f32>(botw::global_at<be<f32>, 0x1014d7c4u>());
    fieldAt<be<f32>>(self, 0x34u) = zero_val;
    fieldAt<be<f32>>(self, 0x38u) = zero_val;
    fieldAt<be<f32>>(self, 0x3cu) = zero_val;
    fieldAt<u8>(self, 0x40u) = 0u;
    fieldAt<u8>(self, 0x41u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x68u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SandwormNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d864u, 0x1048d860u, 0x1014d7a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d784u>>(type);
}

bool SandwormNoticeSound::init_(sead::Heap* heap) { return true; }

void SandwormNoticeSound::loadParams_() {
    getStaticParam(&mRetryDist_s, "RetryDist");
    getStaticParam(&mTargetActorLockOnDist_s, "TargetActorLockOnDist");
    getStaticParam(&mTargetPosLockOnDist_s, "TargetPosLockOnDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02885744, &SandwormNoticeSound::construct);
BOTW_EXPORT(0x02887898, &SandwormNoticeSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028858b4, &SandwormNoticeSound::init_);
BOTW_EXPORT(0x02886c8c, &SandwormNoticeSound::loadParams_);

} // namespace uking::ai
