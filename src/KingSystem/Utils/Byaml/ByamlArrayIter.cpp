// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/ByamlArrayIter.h"

#include "KingSystem/Utils/Byaml/ByamlData.h"
#include "KingSystem/Utils/Byaml/ByamlLocal.h"
#include "botw/abi.h"

namespace al {

ByamlArrayIter* ByamlArrayIter::construct(ByamlArrayIter* self, const u8* data) {
    self = allocateIfNull(self);
    if (self)
        self->mData = data;
    return self;
}

s32 ByamlArrayIter::getSize() const { return getByamlContainerSize(mData); }

const u8* ByamlArrayIter::getTypeTable() const {
    const u8* data = mData;
    return data + 4;
}

// The value table follows the one-byte-per-entry type table, padded to a 4-byte boundary.
const be<u32>* ByamlArrayIter::getDataTable() const {
    const u32 typeTableSize = (static_cast<u32>(getSize()) + 3u) & ~3u;
    const u8* data = mData;
    return reinterpret_cast<const be<u32>*>(data + typeTableSize + 4);
}

bool ByamlArrayIter::getDataByIndex(ByamlData* data, s32 index) const {
    if (index < 0 || index >= getSize())
        return false;
    data->mType = static_cast<ByamlDataType>(getTypeTable()[index]);
    data->mValue = getDataTable()[index];
    return true;
}

BOTW_EXPORT(0x0396d0ec, &ByamlArrayIter::construct);
BOTW_EXPORT(0x0396d130, &ByamlArrayIter::getSize);
BOTW_EXPORT(0x0396d140, &ByamlArrayIter::getTypeTable);
BOTW_EXPORT(0x0396d14c, &ByamlArrayIter::getDataTable);
BOTW_EXPORT(0x0396d184, &ByamlArrayIter::getDataByIndex);

} // namespace al
