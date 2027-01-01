// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/ByamlHashIter.h"

#include "KingSystem/Utils/Byaml/ByamlData.h"
#include "KingSystem/Utils/Byaml/ByamlLocal.h"
#include "botw/abi.h"

namespace al {

ByamlHashIter* ByamlHashIter::construct(ByamlHashIter* self, const u8* data) {
    self = allocateIfNull(self);
    if (self)
        self->mData = data;
    return self;
}

s32 ByamlHashIter::getSize() const {
    if (!mData)
        return 0;
    return getByamlContainerSize(mData);
}

const ByamlHashPair* ByamlHashIter::getPairTable() const {
    if (!mData)
        return nullptr;
    const u8* data = mData;
    return reinterpret_cast<const ByamlHashPair*>(data + 4);
}

bool ByamlHashIter::getDataByIndex(ByamlData* data, s32 index) const {
    if (getSize() < 1)
        return false;
    const auto* pair = offsetByamlPtr<ByamlHashPair>(getPairTable(), static_cast<u32>(index) * 8u);
    if (!pair)
        return false;
    data->set(pair);
    return true;
}

// Pairs are sorted by key index, so the lookup is a binary search.
const ByamlHashPair* ByamlHashIter::findPair(s32 key) const {
    const ByamlHashPair* table = getPairTable();
    if (!table)
        return nullptr;
    s32 lower = 0;
    s32 upper = getSize();
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        const ByamlHashPair* pair = &table[middle];
        const s32 result =
            static_cast<s32>(static_cast<u32>(key) - static_cast<u32>(pair->getKey()));
        if (result < 0)
            upper = middle;
        else if (result > 0)
            lower = middle + 1;
        else
            return pair;
    }
    return nullptr;
}

bool ByamlHashIter::getDataByKey(ByamlData* data, s32 key) const {
    if (getSize() < 1)
        return false;
    const ByamlHashPair* pair = findPair(key);
    if (!pair)
        return false;
    data->set(pair);
    return true;
}

const ByamlHashPair* ByamlHashIter::getPairByIndex(s32 index) const {
    if (index < 0 || index >= getSize())
        return nullptr;
    return getPairTable() + index;
}

BOTW_EXPORT(0x0396d1f8, &ByamlHashIter::construct);
BOTW_EXPORT(0x0396d23c, &ByamlHashIter::getSize);
BOTW_EXPORT(0x0396d25c, &ByamlHashIter::getPairTable);
BOTW_EXPORT(0x0396d270, &ByamlHashIter::getDataByIndex);
BOTW_EXPORT(0x0396d2d8, &ByamlHashIter::findPair);
BOTW_EXPORT(0x0396d364, &ByamlHashIter::getDataByKey);
BOTW_EXPORT(0x0396d3dc, &ByamlHashIter::getPairByIndex);

} // namespace al
