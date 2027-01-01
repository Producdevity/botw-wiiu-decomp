// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/Byaml.h"

#include <bit>

#include "KingSystem/Utils/Byaml/ByamlArrayIter.h"
#include "KingSystem/Utils/Byaml/ByamlHashIter.h"
#include "KingSystem/Utils/Byaml/ByamlLocal.h"
#include "KingSystem/Utils/Byaml/ByamlStringTableIter.h"
#include "botw/abi.h"

namespace al {

bool verifiByamlHeader(const ByamlHeader* header) {
    constexpr u16 cMagic = 0x4259; // "BY"
    if (header->mMagic != cMagic)
        return false;
    const u32 version = header->mVersion;
    return version - 1u < 2u;
}

bool verifiByamlStringTable(const u8* node) {
    if (static_cast<ByamlDataType>(*node) != ByamlDataType::StringTable)
        return false;
    const ByamlStringTableIter table(node);
    const s32 size = table.getSize();
    if (size < 1)
        return false;

    // Every string ends right before the next one starts.
    const be<u32>* addresses = table.getAddressTable();
    for (s32 i = 1; i <= size; ++i) {
        if (*offsetByamlPtr<u8>(node, addresses[i] - 1u) != 0)
            return false;
    }
    for (s32 i = 0; i < size; ++i) {
        if (addresses[i] >= addresses[i + 1])
            return false;
    }
    // The first string follows the node header and the address table.
    if (addresses[0] != static_cast<u32>(size) * 4u + 8u)
        return false;

    for (s32 i = 0; i < size - 1; ++i) {
        if (compareByamlString(table.getString(i), table.getString(i + 1)) > 0)
            return false;
    }
    return true;
}

bool verifiByaml(const u8* data) {
    const auto* header = reinterpret_cast<const ByamlHeader*>(data);
    if (!verifiByamlHeader(header))
        return false;

    const u32 keyTableOffset = header->mHashKeyTableOffset;
    u32 keyTableEnd = 0;
    if (keyTableOffset != 0) {
        const u8* keyTable = offsetByamlPtr<u8>(data, keyTableOffset);
        if (!verifiByamlStringTable(keyTable))
            return false;
        keyTableEnd = ByamlStringTableIter(keyTable).getEndAddress();
    }

    const u32 stringTableOffset = header->mStringTableOffset;
    u32 stringTableEnd = 0;
    if (stringTableOffset != 0) {
        const u8* stringTable = offsetByamlPtr<u8>(data, stringTableOffset);
        if (!verifiByamlStringTable(stringTable))
            return false;
        stringTableEnd = ByamlStringTableIter(stringTable).getEndAddress();
    }

    const u32 rootOffset = header->mRootOffset;
    if (rootOffset == 0)
        return keyTableOffset == 0 && stringTableOffset == 0;
    // The end addresses are relative to their table, so these are only lower bounds.
    if (keyTableOffset != 0) {
        if (stringTableOffset != 0 && keyTableEnd > stringTableOffset)
            return false;
        if (keyTableEnd > rootOffset)
            return false;
    }
    return stringTableOffset == 0 || stringTableEnd <= rootOffset;
}

namespace {

[[maybe_unused]] constexpr u32 cOSBlockMoveAddr = 0x04004fd0u;

[[maybe_unused]] ByamlData* constructByamlData(ByamlData* self) {
    self = allocateIfNull(self);
    if (self) {
        self->mType = ByamlDataType{};
        self->mValue = 0;
    }
    return self;
}

} // namespace

ByamlIter* ByamlIter::constructEmpty(ByamlIter* self) {
    return constructNode(self, nullptr, nullptr);
}

ByamlIter* ByamlIter::constructNode(ByamlIter* self, const u8* data, const u8* rootNode) {
    self = allocateIfNull(self);
    if (self) {
        self->mData = data;
        self->mRootNode = rootNode;
    }
    return self;
}

ByamlIter* ByamlIter::construct(ByamlIter* self, const u8* data) {
    self = allocateIfNull(self);
    if (!self)
        return nullptr;
    self->mData = data;
    self->mRootNode = nullptr;
    if (!data)
        return self;
    if (!verifiByaml(data)) {
        self->mData = nullptr;
        self->mRootNode = nullptr;
        return self;
    }
    const u32 rootOffset = self->getHeader()->mRootOffset;
    if (rootOffset != 0)
        self->mRootNode = offsetByamlPtr<u8>(self->mData, rootOffset);
    return self;
}

ByamlIter* ByamlIter::constructCopy(ByamlIter* self, const ByamlIter* other) {
    self = allocateIfNull(self);
    // The source is only read once the destination exists.
    return self ? constructNode(self, other->mData, other->mRootNode) : nullptr;
}

ByamlIter& ByamlIter::operator=(const ByamlIter& other) {
#if BOTW_GUEST_LAYOUT
    if (this != &other) {
        botw::abi::call<void>(cOSBlockMoveAddr, this, &other, static_cast<u32>(sizeof(ByamlIter)),
                              0u);
    }
#else
    mData = other.mData;
    mRootNode = other.mRootNode;
#endif
    return *this;
}

const ByamlHeader* ByamlIter::getHeader() const {
    const u8* data = mData;
    return reinterpret_cast<const ByamlHeader*>(data);
}

bool ByamlIter::isValid() const { return mData != nullptr; }

bool ByamlIter::isTypeHash() const {
    return mRootNode && static_cast<ByamlDataType>(*mRootNode) == ByamlDataType::Hash;
}

bool ByamlIter::isTypeArray() const {
    return mRootNode && static_cast<ByamlDataType>(*mRootNode) == ByamlDataType::Array;
}

bool ByamlIter::isTypeContainer() const { return isTypeArray() || isTypeHash(); }

s32 ByamlIter::getKeyIndex(const char* key) const {
    const ByamlStringTableIter keyTable(
        offsetByamlPtr<u8>(mData, getHeader()->mHashKeyTableOffset));
    return keyTable.findStringIndex(key);
}

bool ByamlIter::isExistKey(const char* key) const {
    if (!isTypeHash())
        return false;
    const s32 index = getKeyIndex(key);
    if (index < 0)
        return false;
    const ByamlHashIter hash(mRootNode);
    return hash.findPair(index) != nullptr;
}

s32 ByamlIter::getSize() const {
    if (!isTypeContainer())
        return 0;
    return getByamlContainerSize(mRootNode);
}

bool ByamlIter::getByamlDataByKey(ByamlData* data, const char* key) const {
    if (!isTypeHash())
        return false;
    const u32 keyTableOffset = getHeader()->mHashKeyTableOffset;
    if (keyTableOffset == 0)
        return false;
    const ByamlStringTableIter keyTable(offsetByamlPtr<u8>(mData, keyTableOffset));
    const ByamlHashIter hash(mRootNode);

    s32 lower = 0;
    s32 upper = hash.getSize();
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        const ByamlHashPair* pair = hash.getPairByIndex(middle);
        const s32 result = compareByamlString(key, keyTable.getString(pair->getKey()));
        if (result < 0) {
            upper = middle;
        } else if (result > 0) {
            lower = middle + 1;
        } else {
            data->set(pair);
            return true;
        }
    }
    return false;
}

bool ByamlIter::getByamlDataByIndex(ByamlData* data, s32 index) const {
    if (isTypeArray())
        return ByamlArrayIter(mRootNode).getDataByIndex(data, index);
    if (isTypeHash())
        return ByamlHashIter(mRootNode).getDataByIndex(data, index);
    return false;
}

bool ByamlIter::getByamlDataAndKeyName(ByamlData* data, const char** key, s32 index) const {
    if (!isTypeHash())
        return false;
    const ByamlHashPair* pair = ByamlHashIter(mRootNode).getPairByIndex(index);
    if (!pair)
        return false;
    if (data)
        data->set(pair);
    const ByamlStringTableIter keyTable(
        offsetByamlPtr<u8>(mData, getHeader()->mHashKeyTableOffset));
    *reinterpret_cast<gptr<const char>*>(key) = keyTable.getString(pair->getKey());
    return true;
}

bool ByamlIter::getKeyName(const char** key, s32 index) const {
    return getByamlDataAndKeyName(nullptr, key, index);
}

void ByamlIter::getIterFromData(ByamlIter* iter, const ByamlData& data) const {
    const ByamlDataType type = data.getType();
    const u8* file = nullptr;
    const u8* node = nullptr;
    if (type == ByamlDataType::Array || type == ByamlDataType::Hash) {
        file = mData;
        node = offsetByamlPtr<u8>(mData, data.getValue());
    } else if (type == ByamlDataType::Null) {
        file = mData;
    }
    constructNode(iter, file, node);
}

void ByamlIter::getIterByIndex(ByamlIter* iter, s32 index) const {
    ByamlData data;
    if (!getByamlDataByIndex(&data, index))
        data = ByamlData{};
    getIterFromData(iter, data);
}

void ByamlIter::getIterByKey(ByamlIter* iter, const char* key) const {
    ByamlData data;
    if (!getByamlDataByKey(&data, key))
        data = ByamlData{};
    getIterFromData(iter, data);
}

bool ByamlIter::tryGetIterByIndex(ByamlIter* iter, s32 index) const {
    botw::GuestLocal<ByamlIter> child;
    getIterByIndex(child.ptr(), index);
    *iter = *child;
    return iter->isValid();
}

bool ByamlIter::tryGetIterByKey(ByamlIter* iter, const char* key) const {
    botw::GuestLocal<ByamlIter> child;
    getIterByKey(child.ptr(), key);
    *iter = *child;
    return iter->isValid();
}

bool ByamlIter::tryGetStringByIndex(const char** value, s32 index) const {
    ByamlData data;
    return getByamlDataByIndex(&data, index) && tryConvertString(value, &data);
}

bool ByamlIter::tryGetIntByIndex(be<s32>* value, s32 index) const {
    ByamlData data;
    return getByamlDataByIndex(&data, index) && tryConvertInt(value, &data);
}

bool ByamlIter::tryGetUIntByIndex(be<u32>* value, s32 index) const {
    ByamlData data;
    return getByamlDataByIndex(&data, index) && tryConvertUInt(value, &data);
}

bool ByamlIter::tryGetFloatByIndex(be<f32>* value, s32 index) const {
    ByamlData data;
    return getByamlDataByIndex(&data, index) && tryConvertFloat(value, &data);
}

bool ByamlIter::tryGetBoolByIndex(bool* value, s32 index) const {
    ByamlData data;
    return getByamlDataByIndex(&data, index) && tryConvertBool(value, &data);
}

bool ByamlIter::tryGetIntByKey(be<s32>* value, const char* key) const {
    ByamlData data;
    return getByamlDataByKey(&data, key) && tryConvertInt(value, &data);
}

bool ByamlIter::tryGetUIntByKey(be<u32>* value, const char* key) const {
    ByamlData data;
    return getByamlDataByKey(&data, key) && tryConvertUInt(value, &data);
}

bool ByamlIter::tryGetFloatByKey(be<f32>* value, const char* key) const {
    ByamlData data;
    return getByamlDataByKey(&data, key) && tryConvertFloat(value, &data);
}

bool ByamlIter::tryGetBoolByKey(bool* value, const char* key) const {
    ByamlData data;
    return getByamlDataByKey(&data, key) && tryConvertBool(value, &data);
}

bool ByamlIter::tryGetStringByKey(const char** value, const char* key) const {
    ByamlData data;
    if (!getByamlDataByKey(&data, key))
        return false;
    if (data.getType() == ByamlDataType::Null)
        return false;
    return tryConvertString(value, &data);
}

bool ByamlIter::tryConvertString(const char** value, const ByamlData* data) const {
    if (data->getType() != ByamlDataType::String)
        return false;
    const ByamlStringTableIter stringTable(
        offsetByamlPtr<u8>(mData, getHeader()->mStringTableOffset));
    *reinterpret_cast<gptr<const char>*>(value) =
        stringTable.getString(static_cast<s32>(data->getValue()));
    return true;
}

bool ByamlIter::tryConvertInt(be<s32>* value, const ByamlData* data) const {
    if (data->getType() != ByamlDataType::Int)
        return false;
    *value = static_cast<s32>(data->getValue());
    return true;
}

bool ByamlIter::tryConvertUInt(be<u32>* value, const ByamlData* data) const {
    if (data->getType() == ByamlDataType::Int) {
        const s32 signedValue = static_cast<s32>(data->getValue());
        if (signedValue < 0) {
            *value = 0u;
            return false;
        }
        *value = static_cast<u32>(signedValue);
        return true;
    }
    if (data->getType() == ByamlDataType::UInt) {
        *value = data->getValue();
        return true;
    }
    return false;
}

bool ByamlIter::tryConvertFloat(be<f32>* value, const ByamlData* data) const {
    if (data->getType() != ByamlDataType::Float)
        return false;
    *value = std::bit_cast<f32>(data->getValue());
    return true;
}

bool ByamlIter::tryConvertBool(bool* value, const ByamlData* data) const {
    if (data->getType() != ByamlDataType::Bool)
        return false;
    *value = data->getValue() != 0;
    return true;
}

bool ByamlIter::isEqualData(const ByamlIter& other) const {
    if (!isValid() || !other.isValid())
        return false;
    return mData == other.mData && mRootNode == other.mRootNode;
}

BOTW_EXPORT(0x0396d464, &verifiByamlStringTable);
BOTW_EXPORT(0x0396d5ac, &verifiByaml);
BOTW_EXPORT(0x0396bd98, &ByamlIter::constructEmpty);
BOTW_EXPORT(0x0396bec8, &ByamlIter::constructNode);
BOTW_EXPORT(0x0396cf14, &constructByamlData);
BOTW_EXPORT(0x0396bdd8, &ByamlIter::construct);
BOTW_EXPORT(0x0396be78, &ByamlIter::constructCopy);
BOTW_EXPORT(0x0396bf1c, &ByamlIter::operator=);
BOTW_EXPORT(0x0396c1dc, &ByamlIter::getIterByKey);
BOTW_EXPORT(0x0396c2bc, &ByamlIter::tryGetIterByKey);
BOTW_EXPORT(0x0396c450, &ByamlIter::tryGetIntByKey);
BOTW_EXPORT(0x0396c540, &ByamlIter::tryGetUIntByKey);
BOTW_EXPORT(0x0396c600, &ByamlIter::tryGetFloatByKey);
BOTW_EXPORT(0x0396c6c8, &ByamlIter::tryGetBoolByKey);
BOTW_EXPORT(0x0396c764, &ByamlIter::getByamlDataByIndex);
BOTW_EXPORT(0x0396c824, &ByamlIter::getIterByIndex);
BOTW_EXPORT(0x0396c904, &ByamlIter::tryGetIterByIndex);
BOTW_EXPORT(0x0396c948, &ByamlIter::getByamlDataAndKeyName);
BOTW_EXPORT(0x0396cb30, &ByamlIter::tryGetStringByIndex);
BOTW_EXPORT(0x0396cbcc, &ByamlIter::tryGetIntByIndex);
BOTW_EXPORT(0x0396cc68, &ByamlIter::tryGetUIntByIndex);
BOTW_EXPORT(0x0396cd04, &ByamlIter::tryGetFloatByIndex);
BOTW_EXPORT(0x0396cda0, &ByamlIter::tryGetBoolByIndex);
BOTW_EXPORT(0x0396ce88, &ByamlIter::getKeyName);
BOTW_EXPORT(0x0396d438, &verifiByamlHeader);
BOTW_EXPORT(0x0396bf60, &ByamlIter::isValid);
BOTW_EXPORT(0x0396bf70, &ByamlIter::isTypeHash);
BOTW_EXPORT(0x0396bf98, &ByamlIter::isTypeArray);
BOTW_EXPORT(0x0396bfc0, &ByamlIter::isTypeContainer);
BOTW_EXPORT(0x0396bff0, &ByamlIter::getKeyIndex);
BOTW_EXPORT(0x0396c038, &ByamlIter::isExistKey);
BOTW_EXPORT(0x0396c0c0, &ByamlIter::getByamlDataByKey);
BOTW_EXPORT(0x0396c300, &ByamlIter::tryConvertString);
BOTW_EXPORT(0x0396c384, &ByamlIter::tryGetStringByKey);
BOTW_EXPORT(0x0396c42c, &ByamlIter::tryConvertInt);
BOTW_EXPORT(0x0396c4ec, &ByamlIter::tryConvertUInt);
BOTW_EXPORT(0x0396c5dc, &ByamlIter::tryConvertFloat);
BOTW_EXPORT(0x0396c69c, &ByamlIter::tryConvertBool);
BOTW_EXPORT(0x0396ce3c, &ByamlIter::getSize);
BOTW_EXPORT(0x0396ce98, &ByamlIter::isEqualData);

} // namespace al
