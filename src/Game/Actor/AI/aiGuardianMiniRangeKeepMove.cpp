#include "Game/Actor/AI/aiGuardianMiniRangeKeepMove.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <typename HolderType, u32 SlotOffset, u32 RefCountOffset>
void releaseHolderSlot(GuardianMiniRangeKeepMove* self) {
    void* slot = rawPtr(fieldAt<gptr<void>>(self, SlotOffset));
    if (slot == nullptr)
        return;

    void* holder = dynamicCast<HolderType>(rawPtr(fieldAt<gptr<void>>(slot, 0x0u)), 0x0u);
    if (holder != nullptr) {
        s32 ref_count = static_cast<s32>(fieldAt<be<s32>>(holder, RefCountOffset));
        if (ref_count > 0) {
            --ref_count;
            fieldAt<be<s32>>(holder, RefCountOffset) = ref_count;
            if (ref_count <= 0) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, SlotOffset)), 0x0u) = 0u;
                virtualCall<void>(holder, 0x0u, 2u, 3u);
            }
        }
    }
    fieldAt<be<u32>>(self, SlotOffset) = 0u;
}

} // namespace

void GuardianMiniRangeKeepMove::destroy(GuardianMiniRangeKeepMove* self, u32 flags) {
    if (self == nullptr)
        return;

    using HolderType90 = sead::RuntimeTypeInfo::TypeNode<0x1048b3d0u, 0x1048b3d4u, 0x1010a910u>;
    using HolderType8c = sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x1010a8f0u>;

    releaseHolderSlot<HolderType90, 0x90u, 0x18u>(self);
    releaseHolderSlot<HolderType8c, 0x8cu, 0xacu>(self);

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void GuardianMiniRangeKeepMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool GuardianMiniRangeKeepMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c434u, 0x1048c438u, 0x1010a890u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x1010a880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a860u>>(type);
}

void GuardianMiniRangeKeepMove::loadParams_() { botw::abi::call<void>(0x025daeccu, this); }

BOTW_EXPORT(0x0268ef1c, &GuardianMiniRangeKeepMove::destroy);
BOTW_EXPORT(0x0268f270, &GuardianMiniRangeKeepMove::leave_);
BOTW_EXPORT(0x0268f6fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268f738, &aiPostLeave);
BOTW_EXPORT(0x0268f744, &GuardianMiniRangeKeepMove::isChangeable);
BOTW_EXPORT(0x0268f7a0, &GuardianMiniRangeKeepMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0268f274, &GuardianMiniRangeKeepMove::loadParams_);

} // namespace uking::ai
