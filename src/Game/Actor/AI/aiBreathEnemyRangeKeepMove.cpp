// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBreathEnemyRangeKeepMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

template <u32 GuardAddr, u32 TypeAddr, u32 ParentAddr, u32 RefCountOff>
void releaseRefHolder(u8* base, u32 holder_off) {
    auto* holder = rawPtr(fieldAt<gptr<gptr<void>>>(base, holder_off));
    if (holder == nullptr)
        return;

    void* obj = rawPtr(*holder);
    if (botw::global_at<be<u32>, GuardAddr>() == 0u) {
        botw::global_at<be<u32>, GuardAddr>() = 1u;
        botw::global_at<be<u32>, TypeAddr>() = ParentAddr;
    }
    if (obj == nullptr ||
        virtualCall<u32>(obj, 0u, 0u, botw::global_ptr_at<u8, TypeAddr>()) == 0u) {
        obj = nullptr;
    }
    if (obj != nullptr) {
        s32 rc = static_cast<s32>(fieldAt<be<s32>>(obj, RefCountOff));
        if (rc > 0) {
            --rc;
            fieldAt<be<s32>>(obj, RefCountOff) = rc;
            if (rc < 1) {
                *holder = nullptr;
                virtualCall<void>(obj, 0u, 2u, 3u);
            }
        }
    }
    fieldAt<gptr<void>>(base, holder_off) = nullptr;
}

} // namespace

void BreathEnemyRangeKeepMove::destroy(BreathEnemyRangeKeepMove* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100d76acu);
#endif
    botw::abi::call<void>(0x0252f9bcu, self);

    auto* base = reinterpret_cast<u8*>(self);
    releaseRefHolder<0x1048b3d0u, 0x1048b3d4u, 0x100d75a8u, 0x18u>(base, 0x90u);
    releaseRefHolder<0x104877e8u, 0x104877e4u, 0x100d7588u, 0xacu>(base, 0x8cu);

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void BreathEnemyRangeKeepMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mBreathEndDist_s, "BreathEndDist");
    getStaticParam(&mBreathMinTime_s, "BreathMinTime");
}

bool BreathEnemyRangeKeepMove::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x03000003u && botw::abi::call<s32>(0x02530c8cu, this) != 0) {
        botw::abi::call<void>(0x025306a0u, this);
        fieldAt<u8>(this, 0xd8u) = 1u;
    }
    return false;
}

bool BreathEnemyRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b708u, 0x1048b704u, 0x100d7528u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100d7518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d74f8u>>(type);
}

BOTW_EXPORT(0x0252fa7c, &BreathEnemyRangeKeepMove::destroy);
BOTW_EXPORT(0x02530b50, &BreathEnemyRangeKeepMove::loadParams_);
BOTW_EXPORT(0x02530e80, &BreathEnemyRangeKeepMove::handleMessage_);

BOTW_EXPORT(0x02531160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02531210, &BreathEnemyRangeKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
