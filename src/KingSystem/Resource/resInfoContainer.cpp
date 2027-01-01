#include "KingSystem/Resource/resInfoContainer.h"

#include "botw/abi.h"

namespace ksys::res {
namespace {

struct SizeTableResource {
    gptr<const void> vtable;
    gptr<be<u32>> data;
    be<u32> size;
};
BOTW_CHECK_SIZE(SizeTableResource, 0x0c);
BOTW_CHECK_OFFSET(SizeTableResource, data, 4);

struct TableLoadRequest {
    u8 enabled;
    BOTW_PAD(0x01, 3);
    be<u32> priority;
    sead::SafeString requester;
    BOTW_PAD(0x10, 4);
    u8 flags[8];
    BOTW_PAD(0x1c, 4);
    be<u32> alignment;
    be<u32> options[7];
    BOTW_PAD(0x40, 4);
    be<u32> userData;
    sead::SafeString path;
};
BOTW_CHECK_SIZE(TableLoadRequest, 0x50);
BOTW_CHECK_OFFSET(TableLoadRequest, requester, 8);
BOTW_CHECK_OFFSET(TableLoadRequest, path, 0x48);

SizeTableResource* loadTable(void* handle) {
    botw::GuestLocal<TableLoadRequest> request;
    botw::abi::call<void>(0x037e5bfcu, request.ptr());
    request->enabled = 1;
    request->priority = 1;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10334b28u));
    botw::abi::call<void>(0x030b0cb8u, &request->requester, name.ptr());
    request->flags[0] = 0;
    request->flags[1] = 0;
    request->flags[2] = 0;
    request->flags[4] = 0;
    request->flags[5] = 1;
    request->flags[6] = 0;
    request->alignment = 4;
    for (auto& option : request->options)
        option = 0;
    request->userData = 0;
    *name = sead::SafeString::fromGuestAddr(0x10334b40u);
    botw::abi::call<void>(0x030b0cb8u, &request->path, name.ptr());
    auto* resource = botw::abi::call<SizeTableResource*>(0x037e6210u, handle, &request->path,
                                                         request.ptr(), nullptr);
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x10485f08u);
    auto* type = botw::guest_to_host<be<u32>>(0x1048b0d8u);
    if (!*guard) {
        *guard = 1;
        *type = 0x10334b18u;
    }
    if (resource) {
        const u32 checkType = *botw::guest_to_host<be<u32>>(resource->vtable.raw() + 0x0cu);
        if (!botw::abi::call<u32>(checkType, resource, type))
            resource = nullptr;
    }
#endif
    botw::abi::call<void>(0x037e5be8u, request.ptr(), 0);
    return resource;
}

} // namespace

bool ResourceInfoContainer::loadResourceSizeTable() {
    auto* resource = loadTable(mHandle);
    if (!resource)
        return false;
    be<u32>* data = resource->data;
    const bool hasHeader = data[0] == 0x52535442u;
    const s32 hashes = hasHeader ? static_cast<s32>(data[1])
                                 : static_cast<s32>(resource->size / sizeof(HashEntry));
    const s32 names = hasHeader ? static_cast<s32>(data[2]) : 0;
    auto* entries = reinterpret_cast<HashEntry*>(data + (hasHeader ? 3 : 0));
    botw::abi::call<void>(0x037fbff0u);
    if (hashes > 0)
        mHashEntries = {hashes, entries};
    if (names > 0)
        mNameEntries = {names, reinterpret_cast<NameEntry*>(entries + (hashes > 0 ? hashes : 0))};
    for (s32 i = 0; i < names; ++i)
        botw::abi::call<void>(0x037fbff0u);
    for (u32 i = 0; i < 3; ++i)
        botw::abi::call<void>(0x037fbff0u);
    return true;
}

BOTW_EXPORT(0x038ea0d4, &ResourceInfoContainer::loadResourceSizeTable);
} // namespace ksys::res
