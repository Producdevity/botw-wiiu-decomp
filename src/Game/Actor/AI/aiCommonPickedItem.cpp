// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCommonPickedItem.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

CommonPickedItem* CommonPickedItem::construct(CommonPickedItem* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CommonPickedItem*>(detail::allocObject(0x88u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100dd3b8u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);

    detail::writeField<u32>(self, 0x30, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeField<u32>(self, 0x44, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x48));
    detail::writeField<u32>(self, 0x54, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x60, 0u);
    detail::writeField<u8>(self, 0x64, 0u);
    detail::writeGuestPtr(self, 0x68, 0x100dd268u);
    detail::writeField<u32>(self, 0x6c, 0x01800029u);
    detail::writeField<u8>(self, 0x70, 0u);
    detail::writeGuestPtr(self, 0x68, 0x101ad020u);
    detail::writeGuestPtr(self, 0x68, 0x100dd288u);
    detail::writeField<u8>(self, 0x74, 0u);
    detail::writeField<u8>(self, 0x75, 0u);

    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);
    detail::writeField<u32>(self, 0x80, 0u);
    detail::writeField<u32>(self, 0x84, 0u);
    return self;
}

void CommonPickedItem::destroy(CommonPickedItem* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100dd3b8u);
#endif
    if (rawPtr(self->mDropNames.mBuffer) != nullptr) {
        for (s32 i = 0; i < static_cast<s32>(self->mDropNames.mSize); ++i) {
            auto* elem = rawPtr(self->mDropNames.mBuffer) + i;
            virtualCall<void>(elem, 0x4u, 0u, 2u);
        }
        void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, heap_mgr, rawPtr(self->mDropNames.mBuffer));
        virtualCall<void>(heap, 0x0cu, 6u, rawPtr(self->mDropNames.mBuffer));
        self->mDropNames.mSize = 0;
        self->mDropNames.mBuffer = nullptr;
    }

    auto* base = reinterpret_cast<u8*>(self);
    fieldAt<be<u32>>(base, 0x5cu) = 0u;
    fieldAt<be<u32>>(base, 0x60u) = 0u;
    fieldAt<be<s32>>(base, 0x58u) = -1;
    fieldAt<be<s32>>(base, 0x54u) = -1;
    botw::abi::call<void>(0x0378da14u, base + 0x48u);

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void CommonPickedItem::loadParams_() {
    getStaticParam(&mCanGetOnBurning_s, "CanGetOnBurning");
    getStaticParam(&mIsControlNoticeDo_s, "IsControlNoticeDo");
    getStaticParam(&mGetAttKeyName_s, "GetAttKeyName");
    getMapUnitParam(&mIsPlayerPut_m, "IsPlayerPut");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getMapUnitParam(&mDropActor_m, "DropActor");
    getAITreeVariable(&mGetNumLeft_a, "GetNumLeft");
}

bool CommonPickedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3b8u, 0x1048b3bcu, 0x100dd258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dd248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dd1d0u>>(type);
}

BOTW_EXPORT(0x02550308, &CommonPickedItem::construct);
BOTW_EXPORT(0x02550514, &CommonPickedItem::destroy);
BOTW_EXPORT(0x0255124c, &CommonPickedItem::loadParams_);

BOTW_EXPORT(0x02551c00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02551c60, &CommonPickedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
