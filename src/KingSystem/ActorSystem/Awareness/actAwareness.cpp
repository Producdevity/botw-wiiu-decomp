// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"
#include "utility/aglResParameter.h"

#include <cstring>

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHandleCtorAddr = 0x037e5ec0u;
constexpr u32 kHandleDtorAddr = 0x037e6024u;
constexpr u32 kHandleLoadAddr = 0x037e6210u;
constexpr u32 kHandleRequestUnload2Addr = 0x037e6fbcu;
constexpr u32 kLoadRequestCtorAddr = 0x037e5bfcu;
constexpr u32 kLoadRequestDtorAddr = 0x037e5be8u;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kResParameterListSearchIndexAddr = 0x03adf278u;
constexpr u32 kOperatorNewArrayHeapAddr = 0x0308e60cu;
constexpr u32 kGetAwarenessTerrorFlagsAddr = 0x03869894u;
constexpr u32 kGetAwarenessSensorFlagsAddr = 0x03869924u;

constexpr u32 kTerrorFilterInsertAddr = 0x0317b40cu;
constexpr u32 kTerrorFilterFindAddr = 0x0317b3ccu;
constexpr u32 kSensorFilterInsertAddr = 0x0317b670u;
constexpr u32 kSensorFilterFindAddr = 0x0317b630u;
constexpr u32 kSensorFilterBufferInsertAddr = 0x0317b8d4u;
constexpr u32 kSensorFilterBufferFindAddr = 0x0317b894u;

constexpr u32 kDirectResourceGuardAddr = 0x10485eecu;
constexpr u32 kDirectResourceTypeInfoAddr = 0x104868ecu;
constexpr u32 kDirectResourceTypeInfoVtable = 0x1028b150u;
constexpr u32 kNothrowTagAddr = 0x1028b104u;

constexpr u32 kTerrorFilterNodeVtable = 0x1028b188u;
constexpr u32 kSensorFilterNodeVtable = 0x1028b1e8u;
constexpr u32 kSensorFilterBufferNodeVtable = 0x1028b248u;

struct AwarenessResHandle {
    u8 data[0x30];
};
BOTW_CHECK_SIZE(AwarenessResHandle, 0x30);

struct AwarenessLoadRequest {
    BOTW_PAD(0x00, 0x08);
    sead::SafeString mRequester;
    BOTW_PAD(0x10, 0x0a);
    u8 mFlag1a;
    BOTW_PAD(0x1b, 0x35);
};
BOTW_CHECK_SIZE(AwarenessLoadRequest, 0x50);
BOTW_CHECK_OFFSET(AwarenessLoadRequest, mRequester, 0x08);
BOTW_CHECK_OFFSET(AwarenessLoadRequest, mFlag1a, 0x1a);

void* dynamicCastDirectResource(void* resource) {
    auto* guard = botw::guest_to_host<be<u32>>(kDirectResourceGuardAddr);
    auto* typeinfo = botw::guest_to_host<be<u32>>(kDirectResourceTypeInfoAddr);
    if (static_cast<u32>(*guard) == 0u) {
        *typeinfo = kDirectResourceTypeInfoVtable;
        *guard = 1u;
    }
    if (!resource) {
        return nullptr;
    }
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(resource));
    const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
    if (botw::abi::call<u32>(check_fn, resource, typeinfo) == 0u) {
        return nullptr;
    }
    return resource;
}

const agl::utl::ResParameterListData* findArchiveList(void* direct_res, const char* list_name) {
    const u32 raw_data = *botw::guest_to_host<be<u32>>(botw::host_to_guest(direct_res) + 4u);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), raw_data);

    const auto* base = static_cast<const u8*>(archive->mData.get());
    const u32 root_offset = static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + 0x14u));
    auto* root_ptr = reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(base + root_offset + 0x30u));
    botw::GuestLocal<agl::utl::ResParameterList> root_list(root_ptr);

    botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(list_name));
    const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, ss_name.ptr());
    const s32 idx = botw::abi::call<s32>(kResParameterListSearchIndexAddr, root_list.ptr(), hash);
    if (idx == -1) {
        return nullptr;
    }
    const auto* child_base =
        reinterpret_cast<const u8*>(root_list->ptr()) + root_list->ptr()->getListsOffset();
    return reinterpret_cast<const agl::utl::ResParameterListData*>(child_base) + idx;
}

s32 readListNumObjects(const agl::utl::ResParameterListData* list) {
    if (list != nullptr) {
        return list->getNumObjects();
    }
    const auto* null_field = botw::guest_to_host<const volatile u32>(8u);
    return static_cast<s32>(__builtin_bswap32(*null_field) >> 16);
}

template <typename T>
bool allocOrderedSetBuffer(Awareness::OrderedSet<T>& set, s32 count, sead::Heap* heap) {
    using Node = Awareness::TreeNode<T>;
    const u32 total_bytes = static_cast<u32>(count) * static_cast<u32>(sizeof(Node));
    auto* buf = botw::abi::call<Node*>(kOperatorNewArrayHeapAddr, total_bytes, heap, 4u,
                                       botw::guest_to_host<void>(kNothrowTagAddr));
    if (!buf) {
        return false;
    }
    set.mCapacity = count;
    set.mFreeList = buf;
    buf[count - 1].mLeft = nullptr;
    for (s32 i = 0; i < count - 1; ++i) {
        buf[i].mLeft = &buf[i + 1];
    }
    set.mBuffer = buf;
    return true;
}

template <typename T>
void insertOrderedSetValue(Awareness::OrderedSet<T>& set, const T& value, u32 node_vtable,
                           u32 insert_addr, u32 find_addr) {
    using Node = Awareness::TreeNode<T>;
    if (static_cast<s32>(set.mCount) < static_cast<s32>(set.mCapacity)) {
        Node* node = set.mFreeList.get();
        if (node != nullptr) {
            set.mFreeList = node->mLeft;
            node->mLeft = nullptr;
            node->mRight = nullptr;
            node->mColor = 0u;
            node->mValue = value;
            node->mVtable = gptr<const void>::from_raw(node_vtable);
            node->mSet = &set;
        }
        set.mCount = static_cast<s32>(set.mCount) + 1;
        Node* root = botw::abi::call<Node*>(insert_addr, &set, set.mRoot.get(), node);
        set.mRoot = root;
        root->mColor = 1u;
    } else {
        botw::GuestLocal<T> key(value);
        Node* found = botw::abi::call<Node*>(find_addr, &set, set.mRoot.get(), key.ptr());
        if (found != nullptr) {
            found->mValue = value;
        }
    }
}

template <typename FilterT>
bool loadFilterTable(Awareness::OrderedSet<FilterT>& set, AwarenessResHandle& handle,
                     AwarenessLoadRequest& req, const gptr<sead::Heap>& heap, const char* path,
                     const char* list_name, u32 flag_fn_addr, u32 node_vtable, u32 insert_addr,
                     u32 find_addr) {
    botw::GuestLocal<sead::SafeString> ss_path(botw::guest_rodata_cstr(path));
    void* res = botw::abi::call<void*>(kHandleLoadAddr, &handle, ss_path.ptr(), &req, 0u);
    void* direct = dynamicCastDirectResource(res);
    if (!direct) {
        return false;
    }

    const auto* list = findArchiveList(direct, list_name);
    const s32 num_objs = readListNumObjects(list);
    if (num_objs <= 0) {
        return false;
    }
    if (!allocOrderedSetBuffer(set, num_objs, heap.get())) {
        return false;
    }

    if (list->getNumObjects() > 0) {
        const auto* objs = reinterpret_cast<const agl::utl::ResParameterObjData*>(
            reinterpret_cast<const u8*>(list) + list->getObjectsOffset());
        for (s32 i = 0; i != list->getNumObjects(); ++i) {
            const auto& obj = objs[i];
            const u32 target = obj.getParameterObjNameHash();
            u32 flags = 0u;
            const auto* params = reinterpret_cast<const agl::utl::ResParameterData*>(
                reinterpret_cast<const u8*>(&obj) + obj.getParametersOffset());
            for (s32 j = 0; j != static_cast<s32>(obj.getNumParameters()); ++j) {
                const auto& param = params[j];
                const auto* data = reinterpret_cast<const be<s32>*>(
                    reinterpret_cast<const u8*>(&param) + param.getOffset());
                if (static_cast<s32>(*data) != 0) {
                    flags |= botw::abi::call<u32>(flag_fn_addr, param.getParameterNameHash());
                }
            }
            FilterT value;
            value.flags = flags;
            value.target = target;
            insertOrderedSetValue(set, value, node_vtable, insert_addr, find_addr);
        }
    }

    botw::abi::call<void>(kHandleRequestUnload2Addr, &handle);
    return true;
}
#endif

} // namespace

bool Awareness::loadSystemData() {
    if (!mHeap) {
        return false;
    }
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<AwarenessResHandle> handle;
    botw::abi::call<void>(kHandleCtorAddr, handle.ptr());

    botw::GuestLocal<AwarenessLoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtorAddr, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(
            botw::guest_rodata_cstr("AwarenessSystemData"));
        botw::abi::call<void>(kSafeStringAssignAddr, &req->mRequester, requester.ptr());
    }
    req->mFlag1a = 0u;

    const auto cleanup = [&]() {
        botw::abi::call<void>(kLoadRequestDtorAddr, req.ptr(), 0u);
        botw::abi::call<void>(kHandleDtorAddr, handle.ptr(), 2u);
    };

    if (!loadFilterTable(mTerrorFilters, *handle, *req, mHeap, "Awareness/TerrorFilter.bawntable",
                         "TerrorFilter", kGetAwarenessTerrorFlagsAddr, kTerrorFilterNodeVtable,
                         kTerrorFilterInsertAddr, kTerrorFilterFindAddr)) {
        cleanup();
        return false;
    }

    if (!loadFilterTable(mSensorFilters, *handle, *req, mHeap, "Awareness/SensorFilter.bsft",
                         "SensorFilter", kGetAwarenessSensorFlagsAddr, kSensorFilterNodeVtable,
                         kSensorFilterInsertAddr, kSensorFilterFindAddr)) {
        cleanup();
        return false;
    }

    {
        botw::GuestLocal<sead::SafeString> ss_path(
            botw::guest_rodata_cstr("Awareness/SensorFilterBuffer.bsfbt"));
        void* res =
            botw::abi::call<void*>(kHandleLoadAddr, handle.ptr(), ss_path.ptr(), req.ptr(), 0u);
        void* direct = dynamicCastDirectResource(res);
        if (!direct) {
            cleanup();
            return false;
        }

        const auto* list = findArchiveList(direct, "SensorFilterBuffer");
        const s32 num_objs = readListNumObjects(list);
        if (num_objs <= 0 || !allocOrderedSetBuffer(mSensorFilterBuffers, num_objs, mHeap.get())) {
            cleanup();
            return false;
        }

        if (list->getNumObjects() > 0) {
            const auto* objs = reinterpret_cast<const agl::utl::ResParameterObjData*>(
                reinterpret_cast<const u8*>(list) + list->getObjectsOffset());
            // An object with fewer than five parameters keeps the other values of the previous one.
            SensorFilterBuffer entry{};
            for (s32 i = 0; i != list->getNumObjects(); ++i) {
                const auto& obj = objs[i];
                entry.target = obj.getParameterObjNameHash();

                const auto* params = reinterpret_cast<const agl::utl::ResParameterData*>(
                    reinterpret_cast<const u8*>(&obj) + obj.getParametersOffset());
                for (s32 j = 0; j != static_cast<s32>(obj.getNumParameters()); ++j) {
                    const auto& param = params[j];
                    const auto* data = reinterpret_cast<const be<s32>*>(
                        reinterpret_cast<const u8*>(&param) + param.getOffset());
                    const s32 dst_idx = (j < 5) ? j : 0;
                    entry.params[dst_idx] = *data;
                    if (j + 1 > 5) {
                        cleanup();
                        return false;
                    }
                }

                insertOrderedSetValue(mSensorFilterBuffers, entry, kSensorFilterBufferNodeVtable,
                                      kSensorFilterBufferInsertAddr, kSensorFilterBufferFindAddr);
            }
        }

        botw::abi::call<void>(kHandleRequestUnload2Addr, handle.ptr());
    }

    cleanup();
    return true;
#else
    return false;
#endif
}

BOTW_EXPORT(0x03178f48, &Awareness::loadSystemData);

} // namespace ksys::act
