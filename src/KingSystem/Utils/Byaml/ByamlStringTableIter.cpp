// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/ByamlStringTableIter.h"

#include "KingSystem/Utils/Byaml/ByamlLocal.h"
#include "botw/abi.h"

namespace al {

ByamlStringTableIter* ByamlStringTableIter::construct(ByamlStringTableIter* self, const u8* data) {
    self = allocateIfNull(self);
    if (self)
        self->mData = data;
    return self;
}

s32 ByamlStringTableIter::getSize() const { return getByamlContainerSize(mData); }

const be<u32>* ByamlStringTableIter::getAddressTable() const {
    const u8* data = mData;
    return reinterpret_cast<const be<u32>*>(data + 4);
}

u32 ByamlStringTableIter::getStringAddress(s32 index) const {
    return *offsetByamlPtr<be<u32>>(getAddressTable(), static_cast<u32>(index) * 4u);
}

const char* ByamlStringTableIter::getString(s32 index) const {
    return offsetByamlPtr<char>(mData, getStringAddress(index));
}

u32 ByamlStringTableIter::getEndAddress() const { return getAddressTable()[getSize()]; }

s32 ByamlStringTableIter::findStringIndex(const char* str) const {
    const be<u32>* table = getAddressTable();
    s32 lower = 0;
    s32 upper = getSize();
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        const s32 result = compareByamlString(str, offsetByamlPtr<char>(mData, table[middle]));
        if (result < 0)
            upper = middle;
        else if (result > 0)
            lower = middle + 1;
        else
            return middle;
    }
    return -1;
}

BOTW_EXPORT(0x0396cf54, &ByamlStringTableIter::construct);
BOTW_EXPORT(0x0396cf98, &ByamlStringTableIter::getSize);
BOTW_EXPORT(0x0396cfa8, &ByamlStringTableIter::getAddressTable);
BOTW_EXPORT(0x0396cfb4, &ByamlStringTableIter::getStringAddress);
BOTW_EXPORT(0x0396cfdc, &ByamlStringTableIter::getString);
BOTW_EXPORT(0x0396d008, &ByamlStringTableIter::getEndAddress);
BOTW_EXPORT(0x0396d03c, &ByamlStringTableIter::findStringIndex);

} // namespace al
