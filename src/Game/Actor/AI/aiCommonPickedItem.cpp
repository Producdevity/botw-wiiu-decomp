// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCommonPickedItem.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initDropNameElem(CommonPickedItem::FixedSafeString64* elem, u8 nul) {
    elem->mVtable = 0x10263910u;
    elem->mStringTop = elem->mBuffer;
    elem->mVtable = 0x10263950u;
    elem->mBufferSize = 0x40;
    botw::abi::call<void>(0x030b0fbcu, elem);
    elem->mVtable = 0x100dd1e0u;
    *rawPtr(elem->mStringTop) = static_cast<char>(nul);
    elem->mVtable = 0x100dd210u;
}

CommonPickedItem::FixedSafeString64* allocDropNames(sead::Heap* heap, s32 count, u8 nul) {
    sead::Heap* target_heap = heap;
    if (target_heap == nullptr) {
#if BOTW_GUEST_LAYOUT
        target_heap = botw::abi::call<sead::Heap*>(
            0x030aa1acu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c8b0u>()));
#else
        target_heap = botw::abi::call<sead::Heap*>(
            0x030aa1acu, rawPtr(botw::global_at<gptr<void>, 0x1046c8b0u>()));
#endif
    }
    auto* buf = detail::vcallAt<CommonPickedItem::FixedSafeString64*>(
        target_heap, 0x0c, 0x34, static_cast<u32>(count) * 0x4cu, 4u);
    if (buf != nullptr) {
        const s32 n = count < 1 ? 1 : count;
#if BOTW_GUEST_LAYOUT
        const u32 base_ea = botw::host_to_guest(buf);
        for (s32 i = 0; i < n; ++i) {
            const u32 elem_ea = base_ea + static_cast<u32>(i) * 0x4cu;
            if (elem_ea != 0u)
                initDropNameElem(botw::guest_to_host<CommonPickedItem::FixedSafeString64>(elem_ea),
                                 nul);
        }
#else
        for (s32 i = 0; i < n; ++i)
            initDropNameElem(buf + i, nul);
#endif
    }
    return buf;
}

void assignDropName(CommonPickedItem::FixedSafeString64* dst, const sead::SafeString* src, u8 nul) {
    char* dst_top = rawPtr(dst->mStringTop);
    src->callAssureTermination();
    const char* src_top = rawPtr(src->mStringTop);
    if (dst_top == src_top)
        return;

    src->callAssureTermination();
    const char* scan = rawPtr(src->mStringTop);
    s32 len = 0;
#if BOTW_GUEST_LAYOUT
    const u32 scan_ea = botw::host_to_guest(scan);
    while (*botw::guest_to_host<const u8>(scan_ea + static_cast<u32>(len)) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
#else
    while (static_cast<u8>(scan[len]) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
#endif
    if (len >= static_cast<s32>(dst->mBufferSize))
        len = static_cast<s32>(dst->mBufferSize) - 1;
#if BOTW_GUEST_LAYOUT
    const u32 dst_ea = botw::host_to_guest(dst_top);
    botw::abi::call<void>(0x04004fd0u, dst_ea, botw::host_to_guest(src_top), static_cast<u32>(len),
                          0u);
    *botw::guest_to_host<char>(dst_ea + static_cast<u32>(len)) = static_cast<char>(nul);
#else
    if (len > 0)
        std::memmove(dst_top, src_top, static_cast<size_t>(len));
    dst_top[len] = static_cast<char>(nul);
#endif
}

} // namespace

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

bool CommonPickedItem::init_(sead::Heap* heap) {
    void* actor = rawPtr(mActor);
    const u32 has_drop = botw::abi::call<u32>(0x03394870u, actor, 0x0f21f135u);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (has_drop == 0u) {
        mDropCount84 = 1;
        mDropCount78 = 1;
        return true;
    }

    if (static_cast<u8>(*rawPtr(mDropActor_m.mStringTop)) == nul) {
        void* drop_mgr = detail::readPtr(detail::readPtr(actor, 0x39c), 0xac);
        if (drop_mgr == nullptr)
            return false;

        const s32 table_idx = botw::abi::call<s32>(0x035e777cu, drop_mgr, &mDropTable_m);
        if (table_idx < 0)
            return false;

        const s32 count = botw::abi::call<s32>(0x035e75dcu, drop_mgr, table_idx);
        mDropCount78 = count;
        mDropCount84 = count;
        if (count < 1)
            return false;

        if (auto* buf = allocDropNames(heap, count, nul); buf != nullptr) {
            mDropNames.mSize = count;
            mDropNames.mBuffer = buf;
        }

        FixedSafeString64* arr = rawPtr(mDropNames.mBuffer);
        if (arr == nullptr)
            return false;

        u32 idx = 0;
        while (static_cast<s32>(idx) < static_cast<s32>(mDropCount84)) {
#if BOTW_GUEST_LAYOUT
            const u32 arr_ea = botw::host_to_guest(arr);
            const u32 elem_ea = (idx < static_cast<u32>(static_cast<s32>(mDropNames.mSize)))
                                    ? (arr_ea + idx * 0x4cu)
                                    : arr_ea;
            auto* elem = botw::guest_to_host<FixedSafeString64>(elem_ea);
#else
            FixedSafeString64* elem =
                (idx < static_cast<u32>(static_cast<s32>(mDropNames.mSize))) ? (arr + idx) : arr;
#endif
            const auto* src =
                botw::abi::call<const sead::SafeString*>(0x035e71d8u, drop_mgr, table_idx);
            assignDropName(elem, src, nul);
            ++idx;
            arr = rawPtr(mDropNames.mBuffer);
        }
    } else {
        mDropCount78 = 1;
        mDropCount84 = 1;
        if (auto* buf = allocDropNames(heap, 1, nul); buf != nullptr) {
            mDropNames.mBuffer = buf;
            mDropNames.mSize = 1;
        }

        FixedSafeString64* elem = rawPtr(mDropNames.mBuffer);
        if (elem == nullptr)
            return false;

        assignDropName(elem, &mDropActor_m, nul);
    }

    if (rawPtr(mDropNames.mBuffer) != nullptr)
        return true;

    mDropCount78 = 1;
    mDropCount84 = 1;
    if (auto* buf = allocDropNames(heap, 1, nul); buf != nullptr) {
        mDropNames.mBuffer = buf;
        mDropNames.mSize = 1;
    }

    FixedSafeString64* elem = rawPtr(mDropNames.mBuffer);
    if (elem == nullptr)
        return false;

    const auto* fallback = botw::abi::call<const sead::SafeString*>(0x033a436cu);
    assignDropName(elem, fallback, nul);
    return true;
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
BOTW_EXPORT(0x02550610, &CommonPickedItem::init_);
BOTW_EXPORT(0x0255124c, &CommonPickedItem::loadParams_);

BOTW_EXPORT(0x02551c00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02551c60, &CommonPickedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
