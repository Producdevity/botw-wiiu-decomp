// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/Byaml.h"

#include <bit>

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
