// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physSystemData.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
void* dynamicCastResource(void* resource, u32 guard_addr, u32 typeinfo_addr, u32 typeinfo_vtable) {
    auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
    auto* typeinfo = botw::guest_to_host<be<u32>>(typeinfo_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = typeinfo_vtable;
    }
    if (!resource)
        return nullptr;
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(resource));
    const u32 check_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
    if (botw::abi::call<u32>(check_fn, resource, typeinfo) == 0u)
        return nullptr;
    return resource;
}
#endif

void* loadDirectArchive(res::Handle* handle, const char* path, bool pass_request) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<res::LoadRequest> request;
    botw::abi::call<void>(SystemData::kLoadRequestCtor, request.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("physSystemData"));
        botw::abi::call<void>(SystemData::kSafeStringAssign, &request->mRequester, requester.ptr());
    }
    botw::GuestLocal<sead::SafeString> ss_path(path ? botw::guest_rodata_cstr(path) : nullptr);
    void* res = botw::abi::call<void*>(SystemData::kHandleLoad, handle, ss_path.ptr(),
                                       pass_request ? request.ptr() : nullptr, 0u);
    void* direct = dynamicCastResource(res, 0x10485eecu, 0x104868ecu, 0x10333b6cu);
    const u32 raw_data = *botw::guest_to_host<be<u32>>(botw::host_to_guest(direct) + 4u);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    auto* out = botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor,
                                                                archive.ptr(), raw_data);
    void* data = out->mData.get();
    botw::abi::call<void>(SystemData::kLoadRequestDtor, request.ptr(), 0u);
    return data;
#else
    (void)handle;
    (void)path;
    (void)pass_request;
    return nullptr;
#endif
}

} // namespace

void* SystemData::loadLayerTableRes(const LayerMatrix& matrix, s32 type) {
    const char* path = nullptr;
    if (type == 0)
        path = "Physics/System/EntityLayerTable.bphyslayer";
    else if (type == 1)
        path = "Physics/System/SensorLayerTable.bphyslayer";
    return loadDirectArchive(matrix.mResHandle, path, true);
}

void SystemData::loadLayerTable(sead::Heap* heap, GroupFilter* filter, s32 type) {
#if BOTW_GUEST_LAYOUT
    LayerMatrix& matrix = (static_cast<u32>(type) < 2u) ? mLayerMatrices[type] : mLayerMatrices[0];
    {
        botw::GuestLocal<sead::SafeString> list_name(botw::guest_rodata_cstr("LayerTable"));
        matrix.mParamIO.addList(&matrix.mParamList, *list_name);
    }

    const s32 first = static_cast<s32>(filter->mLayerFirst);
    const s32 last = static_cast<s32>(filter->mLayerLast);
    const s32 num_layers = 1 + last - first;

    for (s32 i = 0; i < num_layers; ++i) {
        LayerTable& table = (static_cast<u32>(i) < 32u) ? matrix.mTables[i] : matrix.mTables[0];
        const s32 layer = first + i;
        table.num_layers = num_layers;
        table.filter = filter;
        table.layer = layer;

        botw::GuestLocal<be<s32>> layer_arg(layer);
        const char* layer_name = botw::abi::call<const char*>(kContactLayerToText, layer_arg.ptr());
        botw::GuestLocal<sead::SafeString> ss_obj_name(layer_name);
        matrix.mParamList.addObj(&table, *ss_obj_name);

        for (s32 j = 0; j < num_layers; ++j) {
            botw::GuestLocal<be<s32>> other_arg(first + j);
            const char* other_name =
                botw::abi::call<const char*>(kContactLayerToText, other_arg.ptr());
            auto& param =
                (static_cast<u32>(j) < 32u) ? table.layer_values[j] : table.layer_values[0];
            botw::GuestLocal<sead::SafeString> ss_name(other_name);
            botw::GuestLocal<sead::SafeString> ss_label(other_name);
            botw::GuestLocal<sead::SafeString> ss_meta(
                sead::SafeString::fromGuestAddr(0x10333ae0u));
            param.initializeListNode(*ss_name, *ss_label, *ss_meta, &table);
            param.mValue = 0;
        }
    }

    auto* handle = botw::abi::call<res::Handle*>(kOperatorNewHeap,
                                                 static_cast<u32>(sizeof(res::Handle)), heap, 4u);
    if (handle)
        handle = botw::abi::call<res::Handle*>(kHandleCtor, handle);
    matrix.mResHandle = handle;

    void* archive_data = loadLayerTableRes(matrix, type);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    archive->mData = archive_data;
    botw::abi::call<void>(kApplyLayerTableArchive, this, &matrix, archive.ptr());
#else
    (void)heap;
    (void)filter;
    (void)type;
#endif
}

void* SystemData::loadMaterialTableRes() {
    return loadDirectArchive(mMaterialTableHandle,
                             "Physics/System/PhysicsMaterialTable.bphysmaterial", true);
}

void* SystemData::loadSubMaterialTableRes() {
    return loadDirectArchive(mSubMaterialTableHandle,
                             "Physics/System/PhysicsSubMaterialTable.bphyssubmat", true);
}

void* SystemData::loadContactInfoTableRes(s32 type) {
    const char* path = nullptr;
    if (type == 0)
        path = "Physics/System/EntityContactInfoTable.bphyscontact";
    else if (type == 1)
        path = "Physics/System/SensorContactInfoTable.bphyscontact";
    res::Handle* handle = (static_cast<u32>(type) < 2u) ? mContactInfoTableHandles[type]
                                                        : mContactInfoTableHandles[0];
    return loadDirectArchive(handle, path, false);
}

void* SystemData::loadCharacterCtrlTableRes() {
    return loadDirectArchive(mCharacterCtrlTable.mResHandle,
                             "Physics/System/CharacterControllerTable.bphyscharcon", true);
}

void SystemData::loadCharacterCtrlTable(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    const auto calc_len = [](const char* str) -> s32 {
        constexpr s32 kMaxLen = 0x80000;
        s32 len = 0;
        while (str[len] != '\0') {
            ++len;
            if (len > kMaxLen)
                return 0;
        }
        return len;
    };

    {
        botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x10333f0cu));
        mCharacterCtrlTable.mParamIO.addList(&mCharacterCtrlTable.mParamList, *list_name);
    }

    auto* guard1 = botw::guest_to_host<be<u32>>(0x10485e74u);
    auto* cached_name = botw::guest_to_host<be<u32>>(0x10496824u);
    bool need_lock = false;
    void* lock = nullptr;
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *cached_name = 0u;
        lock = botw::abi::call<void*>(kGetGlobalLock);
        need_lock = true;
    } else if (static_cast<u32>(*cached_name) == 0u) {
        lock = botw::abi::call<void*>(kGetGlobalLock);
        need_lock = true;
    }

    if (need_lock) {
        botw::abi::call<void>(kCriticalSectionLock, lock);
        if (static_cast<u32>(*cached_name) == 0u) {
            auto* static_str = botw::guest_to_host<sead::FixedSafeString<8>>(0x10496810u);
            auto* guard2 = botw::guest_to_host<be<u32>>(0x10485e78u);
            if (static_cast<u32>(*guard2) == 0u) {
                *guard2 = 1u;
                static_str->mStringTop = gptr<const char>::from_raw(0x1049681cu);
                static_str->mVtable = gptr<const void>::from_raw(0x10263950u);
                static_str->mBufferSize = 8;
                botw::abi::call<void>(kBufferedSafeStringInit, static_str);
                static_str->mVtable = gptr<const void>::from_raw(0x10333b04u);

                botw::GuestLocal<sead::SafeString> src(
                    sead::SafeString::fromGuestAddr(0x10333ad8u));
                const u32 dst_raw = static_str->mStringTop.raw();
                src->callAssureTermination();
                const u32 src_raw = src->mStringTop.raw();
                if (dst_raw != src_raw) {
                    src->callAssureTermination();
                    s32 len = calc_len(src->cstr());
                    const s32 buf_size = static_str->mBufferSize;
                    if (len >= buf_size)
                        len = buf_size - 1;
                    botw::abi::call<void>(kMemMove, dst_raw, src_raw, len, 0);
                    *botw::guest_to_host<char>(dst_raw + static_cast<u32>(len)) = '\0';
                }
                static_str->mVtable = gptr<const void>::from_raw(0x10333b34u);
                botw::abi::call<void>(kRegisterDtor, botw::guest_to_host<void>(0x1047cb48u));
            }
            static_str->callAssureTermination();
            if (calc_len(static_str->cstr()) == 7) {
                static_str->callAssureTermination();
                botw::abi::call<void>(kInitStaticName, botw::guest_to_host<void>(0x10496828u),
                                      static_str->cstr(), 1);
            }
            *cached_name = 0x10496828u;
        }
        botw::abi::call<void>(kCriticalSectionUnlock, lock);
    }

    {
        const char* obj_name =
            botw::guest_to_host<gptr<const char>>(static_cast<u32>(*cached_name))->get();
        botw::GuestLocal<sead::SafeString> ss_obj_name(obj_name);
        mCharacterCtrlTable.mParamList.addObj(&mCharacterCtrlTable.mTables[0], *ss_obj_name);
    }

    const f32 default_val = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10333f08u));
    for (s32 i = 0; i < 36; ++i) {
        botw::GuestLocal<be<s32>> idx_arg(i);
        const char* param_name = botw::abi::call<const char*>(kCharCtrlParamToText, idx_arg.ptr());
        auto& param = mCharacterCtrlTable.mTables[0].params[i];
        botw::GuestLocal<sead::SafeString> ss_name(param_name);
        botw::GuestLocal<sead::SafeString> ss_label(param_name);
        botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(0x10333ae1u));
        param.initializeListNode(*ss_name, *ss_label, *ss_meta, &mCharacterCtrlTable.mTables[0]);
        param.mValue = default_val;
    }

    auto* handle = botw::abi::call<res::Handle*>(kOperatorNewHeap,
                                                 static_cast<u32>(sizeof(res::Handle)), heap, 4u);
    if (handle)
        handle = botw::abi::call<res::Handle*>(kHandleCtor, handle);
    mCharacterCtrlTable.mResHandle = handle;

    void* archive_data = loadCharacterCtrlTableRes();
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    archive->mData = archive_data;
    botw::abi::call<void>(kApplyCharCtrlTableArchive, this, &mCharacterCtrlTable, archive.ptr());
#else
    (void)heap;
#endif
}

void SystemData::loadRagdollCtrlKeyList(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* handle = botw::abi::call<res::Handle*>(kOperatorNewHeap,
                                                 static_cast<u32>(sizeof(res::Handle)), heap, 4u);
    if (handle)
        handle = botw::abi::call<res::Handle*>(kHandleCtor, handle);
    mRagdollCtrlKeyListHandle = handle;

    botw::GuestLocal<res::LoadRequest> request;
    botw::abi::call<void>(kLoadRequestCtor, request.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(botw::guest_rodata_cstr("physSystemData"));
        botw::abi::call<void>(kSafeStringAssign, &request->mRequester, requester.ptr());
    }
    botw::GuestLocal<sead::SafeString> ss_path(
        botw::guest_rodata_cstr("Physics/System/RagdollControllerKeyList.brgcon"));
    void* res = botw::abi::call<void*>(kHandleLoad, mRagdollCtrlKeyListHandle.get(), ss_path.ptr(),
                                       request.ptr(), 0u);
    mRagdollCtrlKeyList = static_cast<RagdollControllerKeyList*>(
        dynamicCastResource(res, 0x104964bcu, 0x10496808u, 0x10333b8cu));
    botw::abi::call<void>(kLoadRequestDtor, request.ptr(), 0u);
#else
    (void)heap;
#endif
}

BOTW_EXPORT(0x038dc5ac, &SystemData::loadLayerTableRes);
BOTW_EXPORT(0x038dc6e0, &SystemData::loadLayerTable);
BOTW_EXPORT(0x038dc908, &SystemData::loadMaterialTableRes);
BOTW_EXPORT(0x038dca04, &SystemData::loadSubMaterialTableRes);
BOTW_EXPORT(0x038dcbd8, &SystemData::loadContactInfoTableRes);
BOTW_EXPORT(0x038dce58, &SystemData::loadCharacterCtrlTableRes);
BOTW_EXPORT(0x038dcf54, &SystemData::loadCharacterCtrlTable);

} // namespace ksys::phys
