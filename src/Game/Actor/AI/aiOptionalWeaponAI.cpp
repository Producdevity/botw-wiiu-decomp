#include "Game/Actor/AI/aiOptionalWeaponAI.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct FlowchartListNode {
    gptr<FlowchartListNode> mPrev{};
    gptr<FlowchartListNode> mNext{};
};
BOTW_CHECK_SIZE(FlowchartListNode, 0x08);

struct FlowchartInnerEntry {
    gptr<u8> mArrA{};
    be<u32> mArrACount{};
    be<u32> mArrACap{};
    gptr<void> mArrAAlloc{};
    gptr<u8> mArrB{};
    be<u32> mArrBCount{};
    be<u32> mArrBCap{};
    gptr<void> mArrBAlloc{};
    be<u32> mField20{};
    be<u32> mField24{};
    u8 mFlag28{};
    u8 mFlag29{};
    BOTW_PAD(0x2a, 0x02);
};
BOTW_CHECK_SIZE(FlowchartInnerEntry, 0x2c);

struct FlowchartOuterEntry {
    be<u32> mField00{};
    be<u32> mField04{};
    gptr<void> mAlloc{};
    gptr<FlowchartInnerEntry> mEntries{};
    be<u32> mCount{};
    be<u32> mCap{};
};
BOTW_CHECK_SIZE(FlowchartOuterEntry, 0x18);

struct SignalFlowchartRootView {
    BOTW_PAD(0x00, 0x28);
    sead::SafeString mFlowchartName{};
    gptr<void> mField30{};
    be<u32> mField34{};
    u8 mSub38[0x14]{};
    gptr<FlowchartOuterEntry> mOuterEntries{};
    be<u32> mOuterCount{};
    gptr<u8> mVec54{};
    be<u32> mVec54Count{};
    be<u32> mVec54Cap{};
    gptr<void> mVec54Alloc{};
    BOTW_PAD(0x64, 0x0c);
    be<u32> mField70{};
    BOTW_PAD(0x74, 0x0c);
    be<s32> mField80{};
    be<s32> mField84{};
    BOTW_PAD(0x88, 0x14c);
    FlowchartListNode mListHead{};
    BOTW_PAD(0x1dc, 0x16);
    u8 mFlag1F2{};
};
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mFlowchartName, 0x28);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mField30, 0x30);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mField34, 0x34);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mSub38, 0x38);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mOuterEntries, 0x4c);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mOuterCount, 0x50);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mVec54, 0x54);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mVec54Count, 0x58);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mVec54Cap, 0x5c);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mVec54Alloc, 0x60);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mField70, 0x70);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mField80, 0x80);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mField84, 0x84);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mListHead, 0x1d4);
BOTW_CHECK_OFFSET(SignalFlowchartRootView, mFlag1F2, 0x1f2);

struct FlowchartInitStack {
    be<u32> mVal08{};
    gptr<const char> mStr1Ptr{};
    be<s32> mStr1Len{};
    gptr<const char> mStr2Ptr{};
    be<s32> mStr2Len{};
    gptr<be<u32>> mPtr1C{};
    gptr<gptr<const char>> mPtr20{};
    be<u32> mCb0{};
    be<u32> mCb1{};
    gptr<sead::Heap> mHeap0{};
    gptr<sead::Heap> mHeap1{};
    gptr<be<u32>> mCtxPtr0{};
    gptr<gptr<const char>> mCtxPtr1{};
    be<u32> mCtx10{};
    be<s32> mCtx14{};
    be<u32> mCopyCb0{};
    be<u32> mCopyCb1{};
    gptr<sead::Heap> mCopyHeap0{};
    gptr<sead::Heap> mCopyHeap1{};
};
BOTW_CHECK_SIZE(FlowchartInitStack, 0x4c);

void destroyInnerEntry(FlowchartInnerEntry& entry) {
    if (void* arr_b = rawPtr(entry.mArrB); arr_b != nullptr) {
        entry.mArrBCap = 0u;
        entry.mArrBCount = 0u;
        entry.mArrB = nullptr;
        virtualCall<void>(rawPtr(entry.mArrBAlloc), 0x0u, 2u, arr_b);
    }
    entry.mArrBAlloc = nullptr;
    entry.mArrBCount = 0u;

    if (void* arr_a = rawPtr(entry.mArrA); arr_a != nullptr) {
        entry.mArrACap = 0u;
        entry.mArrACount = 0u;
        entry.mArrA = nullptr;
        virtualCall<void>(rawPtr(entry.mArrAAlloc), 0x0u, 2u, arr_a);
    }
    entry.mArrAAlloc = nullptr;
    entry.mArrACount = 0u;
}

void destroyOuterEntry(FlowchartOuterEntry& outer) {
    outer.mField04 = 0u;
    if (FlowchartInnerEntry* entries = rawPtr(outer.mEntries); entries != nullptr) {
        const u32 count = outer.mCount;
        for (u32 i = 0u; i < count; ++i)
            destroyInnerEntry(entries[i]);
        outer.mEntries = nullptr;
        outer.mCount = 0u;
        virtualCall<void>(rawPtr(outer.mAlloc), 0x0u, 2u, entries);
    }
    outer.mAlloc = nullptr;
}

} // namespace

bool OptionalWeaponAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901dcu, 0x10492958u, 0x1029cd6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029cd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029cd4cu>>(type);
}

bool initSignalFlowchartRootAI(ksys::act::ai::Ai* self, sead::Heap* heap) {
    auto* const view = reinterpret_cast<SignalFlowchartRootView*>(self);
    if (!botw::global_at<gptr<void>, 0x1046d640u>()) {
        void* const mgr = botw::abi::call<void*>(0x037d36acu);
        botw::abi::call<void>(0x03274af0u, mgr);
        view->mFlag1F2 = 1u;
    }

    void* const mgr = botw::global_at<gptr<void>, 0x1046d640u>();
    void* const sub = rawPtr(fieldAt<gptr<void>>(mgr, 0x20u));
    view->mField30 = sub;
    const u32 val =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(sub, 0x28u)), 0x0u));
    view->mField34 = val;

    view->mFlowchartName.callAssureTermination();
    const char* const name_cstr = (view->mFlag1F2 != 0u)
                                      ? botw::global_ptr_at<const char, 0x1029d4e4u>()
                                      : static_cast<const char*>(view->mFlowchartName.cstr());
    const char* const prefix_cstr = botw::global_ptr_at<const char, 0x1029d4d4u>();

    botw::GuestLocal<FlowchartInitStack> stk;
    stk->mVal08 = val;
    stk->mStr1Ptr = prefix_cstr;
    stk->mStr1Len = static_cast<s32>(std::strlen(prefix_cstr));
    stk->mStr2Ptr = name_cstr;
    stk->mStr2Len = name_cstr ? static_cast<s32>(std::strlen(name_cstr)) : 0;
    stk->mPtr1C = &stk->mVal08;
    stk->mPtr20 = &stk->mStr1Ptr;
    stk->mCb0 = 0x031ea2f0u;
    stk->mCb1 = 0x031ea31cu;
    stk->mHeap0 = heap;
    stk->mHeap1 = heap;
    stk->mCtxPtr0 = &stk->mVal08;
    stk->mCtxPtr1 = &stk->mStr1Ptr;
    stk->mCtx10 = 0u;
    stk->mCtx14 = -1;

    if (botw::abi::call<u32>(0x03c60aacu, &stk->mCtxPtr0, &stk->mStr1Ptr, &stk->mStr2Ptr) == 0u)
        return false;

    stk->mCopyCb0 = stk->mCb0;
    stk->mCopyCb1 = stk->mCb1;
    stk->mCopyHeap0 = stk->mHeap0;
    stk->mCopyHeap1 = stk->mHeap1;
    if (botw::abi::call<u32>(0x03c62540u, &stk->mCtxPtr0, view->mSub38, &stk->mCopyCb0) == 0u)
        return false;

    for (u32 i = 0u; i < static_cast<u32>(view->mOuterCount); ++i) {
        FlowchartOuterEntry& outer = rawPtr(view->mOuterEntries)[i];
        for (u32 j = 0u; j < static_cast<u32>(outer.mCount); ++j) {
            FlowchartInnerEntry& inner = rawPtr(outer.mEntries)[j];
            if (inner.mFlag29 != 0u && inner.mFlag28 == 0u)
                botw::abi::call<void>(0x03274cc4u, self, &inner, static_cast<u32>(inner.mField24));
        }
    }

    for (u32 i = 0u; i < static_cast<u32>(view->mOuterCount); ++i) {
        FlowchartOuterEntry& outer = rawPtr(view->mOuterEntries)[i];
        for (u32 j = 0u; j < static_cast<u32>(outer.mCount); ++j) {
            FlowchartInnerEntry& inner = rawPtr(outer.mEntries)[j];
            if (inner.mFlag29 != 0u && inner.mFlag28 != 0u) {
                for (u32 k = 0u; k < static_cast<u32>(inner.mArrACount); ++k) {
                    u8* const item = rawPtr(inner.mArrA) + k * 0x0cu;
                    botw::abi::call<void>(
                        0x0327513cu, self, item, static_cast<u32>(fieldAt<be<u32>>(item, 0x08u)),
                        static_cast<u32>(inner.mField24), static_cast<u32>(inner.mField20));
                }
            }
        }
    }

    for (u32 i = 0u; i < static_cast<u32>(view->mOuterCount); ++i) {
        FlowchartOuterEntry& outer = rawPtr(view->mOuterEntries)[i];
        for (u32 j = 0u; j < static_cast<u32>(outer.mCount); ++j) {
            FlowchartInnerEntry& inner = rawPtr(outer.mEntries)[j];
            if (inner.mFlag29 != 0u && inner.mFlag28 != 0u) {
                for (u32 k = 0u; k < static_cast<u32>(inner.mArrBCount); ++k) {
                    u8* const item = rawPtr(inner.mArrB) + k * 0x0cu;
                    botw::abi::call<void>(
                        0x03275298u, self, item, static_cast<u32>(fieldAt<be<u32>>(item, 0x08u)),
                        static_cast<u32>(inner.mField24), static_cast<u32>(inner.mField20));
                }
            }
        }
    }

    return true;
}

void destroySignalFlowchartRootAI(ksys::act::ai::Ai* self, u32 flags) {
    if (!self)
        return;

    auto* const view = reinterpret_cast<SignalFlowchartRootView*>(self);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1029d520u);
#endif
    if (view->mFlag1F2 != 0u)
        botw::abi::call<void>(0x03274320u, self);

    FlowchartListNode* const next = rawPtr(view->mListHead.mNext);
    FlowchartListNode* const prev = rawPtr(view->mListHead.mPrev);
    FlowchartListNode* const next_prev = rawPtr(next->mPrev);
    prev->mNext = next;
    FlowchartListNode* const prev_reloaded = rawPtr(view->mListHead.mPrev);
    next->mPrev = prev_reloaded;
    next_prev->mNext = &view->mListHead;
    view->mListHead.mPrev = next_prev;

    view->mField70 = 0u;
    view->mField84 = -1;
    view->mField80 = -1;

    if (FlowchartOuterEntry* const outer = rawPtr(view->mOuterEntries); outer != nullptr) {
        const u32 count = view->mOuterCount;
        for (u32 i = 0u; i < count; ++i)
            destroyOuterEntry(outer[i]);
        view->mOuterEntries = nullptr;
        view->mOuterCount = 0u;
        virtualCall<void>(view->mSub38, 0x0u, 2u, outer);
    }

    const u32 vec54_count = view->mVec54Count;
    u8* const vec54 = rawPtr(view->mVec54);
    for (u32 i = 0u; i < vec54_count; ++i)
        botw::abi::call<void>(0x03c5f418u, view->mSub38, vec54 + i * 0x14u);

    view->mVec54Cap = 0u;
    view->mVec54Count = 0u;
    view->mVec54 = nullptr;
    if (vec54 != nullptr)
        virtualCall<void>(rawPtr(view->mVec54Alloc), 0x0u, 2u, vec54);
    view->mVec54Alloc = nullptr;

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

BOTW_EXPORT(0x03272dd0, (&constructAiZero<OptionalWeaponAI, kAiCtor, 0x1029d014u>));
BOTW_EXPORT(0x03274054, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03274090, &aiPostLeave);
BOTW_EXPORT(0x0327409c, &OptionalWeaponAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03274158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x03275324, &initSignalFlowchartRootAI);

} // namespace uking::ai
