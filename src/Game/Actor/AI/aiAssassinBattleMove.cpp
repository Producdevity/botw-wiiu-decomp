#include "Game/Actor/AI/aiAssassinBattleMove.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace {

template <typename TypeNode, s32 RefCountOffset>
void releaseGuardedRef(void* self, s32 holder_offset) {
    if (action::detail::addOffset(self, holder_offset) == nullptr)
        return;
    void* holder = action::detail::readPtr(self, holder_offset);
    if (holder == nullptr)
        return;
    void* obj = action::detail::readPtr(holder, 0);
    const auto* rtti = TypeNode::get();
    if (obj == nullptr || action::detail::vcallAt<s32>(obj, 0, 0xc, rtti) == 0)
        obj = nullptr;
    if (obj != nullptr) {
        s32 ref = action::detail::readField<s32>(obj, RefCountOffset);
        if (ref > 0) {
            --ref;
            action::detail::writeField<s32>(obj, RefCountOffset, ref);
            if (ref < 1) {
                action::detail::writeField<u32>(holder, 0, 0u);
                action::detail::vcallAt<void>(obj, 0, 0x1c, 3);
            }
        }
    }
    action::detail::writeField<u32>(self, holder_offset, 0u);
}

} // namespace

void AssassinBattleMove::destroy(AssassinBattleMove* self, u32 flags) {
    if (!self)
        return;
    releaseGuardedRef<sead::RuntimeTypeInfo::TypeNode<0x1048b3d0u, 0x1048b3d4u, 0x100cd098u>, 0x18>(
        self, 0x90);
    releaseGuardedRef<sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x100cd078u>, 0xac>(
        self, 0x8c);
    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        action::detail::freeObject(self);
}

bool AssassinBattleMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d7ca0u, this, heap);
}

void AssassinBattleMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool AssassinBattleMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool AssassinBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3e8u, 0x1048b3ecu, 0x100cd068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100cd058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd038u>>(type);
}

BOTW_EXPORT(0x024e86d0, &AssassinBattleMove::destroy);
BOTW_EXPORT(0x024e88a0, &AssassinBattleMove::init_);
BOTW_EXPORT(0x024e8c74, &AssassinBattleMove::leave_);
BOTW_EXPORT(0x024e902c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e9068, &aiPostLeave);
BOTW_EXPORT(0x024e9074, &AssassinBattleMove::isChangeable);
BOTW_EXPORT(0x024e90dc, &AssassinBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
