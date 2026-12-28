// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
// Helpers that the parsers of the physics parameters share.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameterIO.h"
#include "utility/aglResParameter.h"

namespace sead {
class Heap;
}

namespace ksys::phys::detail {

#if BOTW_GUEST_LAYOUT

struct HeapView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(HeapView, mVtable, 0x0c);

struct ResArchiveHeaderView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mRootListOffset;
    BOTW_PAD(0x18, 0x18);
};
BOTW_CHECK_SIZE(ResArchiveHeaderView, 0x30);

/// The heap itself, or the current one when it is null.
inline sead::Heap* heapOrCurrent(sead::Heap* heap) {
    if (heap)
        return heap;
    void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
    return botw::abi::call<sead::Heap*>(0x030aa1acu, heap_mgr);
}

/// sead::Heap::tryAlloc for an array of count elements.
template <typename T> inline T* tryAllocArray(sead::Heap* heap, s32 count) {
    const u32 vtable = reinterpret_cast<const HeapView*>(heap)->mVtable.raw();
    const u32 try_alloc = *botw::guest_to_host<be<u32>>(vtable + 0x34u);
    return botw::abi::call<T*>(try_alloc, heap,
                               static_cast<u32>(count) * static_cast<u32>(sizeof(T)), 4u);
}

inline agl::utl::ResParameterListData* getRootList(const agl::utl::ResParameterArchive& archive) {
    auto* data = static_cast<u8*>(static_cast<void*>(archive.mData));
    const u32 offset = reinterpret_cast<const ResArchiveHeaderView*>(data)->mRootListOffset;
    return reinterpret_cast<agl::utl::ResParameterListData*>(data + offset +
                                                             sizeof(ResArchiveHeaderView));
}

inline agl::utl::ResParameterListData* getLists(agl::utl::ResParameterListData* list) {
    return reinterpret_cast<agl::utl::ResParameterListData*>(reinterpret_cast<u8*>(list) +
                                                             list->getListsOffset());
}

inline agl::utl::ResParameterObjData* getObjects(agl::utl::ResParameterListData* list) {
    return reinterpret_cast<agl::utl::ResParameterObjData*>(reinterpret_cast<u8*>(list) +
                                                            list->getObjectsOffset());
}

/// Reads the values of one object from the archive.
inline void applyResObj(agl::utl::IParameterObj* obj, agl::utl::ResParameterObjData* data) {
    botw::GuestLocal<agl::utl::ResParameterObj> primary(data);
    botw::GuestLocal<agl::utl::ResParameterObj> secondary(nullptr);
    botw::abi::call<void>(0x03ad51fcu, obj, false, primary.ptr(), secondary.ptr(), nullptr, 0.0f);
}

/// The part of sead::BufferedSafeString::copy after both strings are terminated.
inline void copyTerminated(sead::BufferedSafeString* dst, const char* src) {
    char* buffer = const_cast<char*>(dst->cstr());
    if (buffer == src)
        return;

    const char null_char = *botw::guest_to_host<const char>(0x10263a00u);
    s32 length = 0;
    while (src[length] != null_char) {
        ++length;
        if (length > sead::SafeString::kMaxLength) {
            length = 0;
            break;
        }
    }
    if (length >= static_cast<s32>(dst->mBufferSize))
        length = static_cast<s32>(dst->mBufferSize) - 1;
    botw::abi::call<void*>(0x04004fd0u, buffer, src, static_cast<u32>(length), 0u);
    buffer[length] = null_char;
}

#endif

} // namespace ksys::phys::detail
