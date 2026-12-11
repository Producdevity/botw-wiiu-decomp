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

} // namespace ksys::phys
