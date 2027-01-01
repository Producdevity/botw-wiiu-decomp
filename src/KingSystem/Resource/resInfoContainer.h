#pragma once

#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace ksys::res {

class ResourceInfoContainer {
  public:
    struct HashEntry {
        be<u32> hash;
        be<s32> size;
    };

    struct NameEntry {
        char name[0x80];
        be<s32> size;
    };

    bool loadResourceSizeTable();
    s32 getResourceSizeByHash(u32 hash) const;
    s32 getResourceSize(const sead::SafeString& name) const;

    u8 mHandle[0x30];
    sead::Buffer<HashEntry> mHashEntries;
    sead::Buffer<NameEntry> mNameEntries;
    gptr<const void> mVtable;
};

BOTW_CHECK_SIZE(ResourceInfoContainer::HashEntry, 0x08);
BOTW_CHECK_SIZE(ResourceInfoContainer::NameEntry, 0x84);
BOTW_CHECK_OFFSET(ResourceInfoContainer::NameEntry, size, 0x80);
BOTW_CHECK_SIZE(ResourceInfoContainer, 0x44);
BOTW_CHECK_OFFSET(ResourceInfoContainer, mHashEntries, 0x30);
BOTW_CHECK_OFFSET(ResourceInfoContainer, mNameEntries, 0x38);
BOTW_CHECK_OFFSET(ResourceInfoContainer, mVtable, 0x40);

} // namespace ksys::res
