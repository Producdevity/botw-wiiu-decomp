// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstRangeKeepMove.h"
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

void AssassinBossFirstRangeKeepMove::destroy(AssassinBossFirstRangeKeepMove* self, u32 flags) {
    if (!self)
        return;

    auto* base = reinterpret_cast<u8*>(self);
    releaseRefHolder<0x1048b3d0u, 0x1048b3d4u, 0x100ce20cu, 0x18u>(base, 0x90u);
    releaseRefHolder<0x104877e8u, 0x104877e4u, 0x100ce1ecu, 0xacu>(base, 0x8cu);

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void AssassinBossFirstRangeKeepMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mNoMoveAnchorDist_s, "NoMoveAnchorDist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

void AssassinBossFirstRangeKeepMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool AssassinBossFirstRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b434u, 0x1048b430u, 0x100ce1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100ce1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ce1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ce1acu>>(type);
}

BOTW_EXPORT(0x024f0290, &AssassinBossFirstRangeKeepMove::destroy);
BOTW_EXPORT(0x024f0a28, &AssassinBossFirstRangeKeepMove::loadParams_);

BOTW_EXPORT(0x024f0a24, &AssassinBossFirstRangeKeepMove::leave_);
BOTW_EXPORT(0x024f0cf8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f0da8, &AssassinBossFirstRangeKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
