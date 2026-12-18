// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCommonPickedItem.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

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

BOTW_EXPORT(0x02550514, &CommonPickedItem::destroy);
BOTW_EXPORT(0x0255124c, &CommonPickedItem::loadParams_);

BOTW_EXPORT(0x02551c00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02551c60, &CommonPickedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
