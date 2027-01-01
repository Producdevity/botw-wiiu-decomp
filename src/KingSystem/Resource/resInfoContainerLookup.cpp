#include "KingSystem/Resource/resInfoContainer.h"

#include "botw/abi.h"
#include "codec/seadHashCRC32.h"

#include <algorithm>

namespace ksys::res {
namespace {

s32 compareHash(const ResourceInfoContainer::HashEntry& entry, const be<u32>& hash) {
    if (entry.hash > hash)
        return 1;
    return entry.hash < hash ? -1 : 0;
}

s32 comparePath(const char* path, const sead::SafeString& key) {
    botw::GuestLocal<sead::SafeString> name(path);
    name->callAssureTermination();
    name->callAssureTermination();
    key.callAssureTermination();
    const auto* lhs = reinterpret_cast<const u8*>(name->cstr());
    const auto* rhs = reinterpret_cast<const u8*>(key.cstr());
    if (lhs == rhs)
        return 0;
    for (s32 i = 0; i < sead::SafeString::kMaxLength; ++i) {
        if (lhs[i] != rhs[i])
            return lhs[i] - rhs[i];
        if (!lhs[i])
            break;
    }
    return 0;
}

s32 compareName(const ResourceInfoContainer::NameEntry& entry, const sead::SafeString& key) {
    // Each comparison invokes the key's virtual termination check.
    if (comparePath(entry.name, key) > 0)
        return 1;
    return comparePath(entry.name, key) < 0 ? -1 : 0;
}

template <typename T> const T& entryAt(const sead::Buffer<T>& buffer, s32 index) {
#if BOTW_GUEST_LAYOUT
    const u32 offset = static_cast<u32>(index) * static_cast<u32>(sizeof(T));
    return *botw::guest_to_host<T>(buffer.mBuffer.raw() + offset);
#else
    return buffer.mBuffer[index];
#endif
}

template <typename T, typename Key>
s32 binarySearch(const sead::Buffer<T>& entries, const Key& key,
                 s32 (*compare)(const T&, const Key&)) {
    if (!entries.size())
        return -1;
    s32 first = 0;
    s32 last = static_cast<s32>(static_cast<u32>(entries.size()) - 1u);
    while (first < last) {
        const s32 middle = static_cast<s32>(static_cast<u32>(first) + static_cast<u32>(last)) / 2;
        const s32 order = compare(entryAt(entries, middle), key);
        if (order < 0)
            first = middle + 1;
        else if (order > 0)
            last = middle;
        else
            return middle;
    }
    return compare(entryAt(entries, first), key) == 0 ? first : -1;
}

template <typename T, typename Key>
s32 findSize(const sead::Buffer<T>& entries, const Key& key, s32 (*compare)(const T&, const Key&)) {
    const s32 index = binarySearch(entries, key, compare);
    // The first table entry is excluded, even on an exact match.
    if (index <= 0)
        return 0;
    return std::max(0, static_cast<s32>(entries[index].size));
}

} // namespace

s32 ResourceInfoContainer::getResourceSizeByHash(u32 hash) const {
    botw::GuestLocal<be<u32>> key(hash);
    return findSize(mHashEntries, *key, compareHash);
}

s32 ResourceInfoContainer::getResourceSize(const sead::SafeString& name) const {
    name.callAssureTermination();
    const s32 size = getResourceSizeByHash(sead::HashCRC32::calcStringHash(name.cstr()));
    return size ? size : findSize(mNameEntries, name, compareName);
}

BOTW_EXPORT(0x038ea344, &compareHash);
BOTW_EXPORT(0x038ea370, &ResourceInfoContainer::getResourceSizeByHash);
BOTW_EXPORT(0x038ea464, &compareName);
BOTW_EXPORT(0x038ea62c, &ResourceInfoContainer::getResourceSize);

} // namespace ksys::res
