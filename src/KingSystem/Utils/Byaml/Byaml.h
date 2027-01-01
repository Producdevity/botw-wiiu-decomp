// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Utils/Byaml/ByamlData.h"
#include "botw/mem.h"

namespace al {

struct ByamlHeader;

class ByamlIter {
  public:
    ByamlIter() = default;
    ByamlIter(const u8* data, const u8* rootNode) : mData(data), mRootNode(rootNode) {}

    ByamlIter& operator=(const ByamlIter& other);
    ByamlIter(const ByamlIter& other) = default;

    const u8* getData() const { return mData; }
    const u8* getRootNode() const { return mRootNode; }

    bool isValid() const;
    bool isTypeHash() const;
    bool isTypeArray() const;
    bool isTypeContainer() const;
    s32 getKeyIndex(const char* key) const;
    bool isExistKey(const char* key) const;
    s32 getSize() const;

    bool getByamlDataByIndex(ByamlData* data, s32 index) const;
    bool getByamlDataByKey(ByamlData* data, const char* key) const;
    bool getByamlDataAndKeyName(ByamlData* data, const char** key, s32 index) const;
    bool getKeyName(const char** key, s32 index) const;

    bool tryGetIterByIndex(ByamlIter* iter, s32 index) const;
    bool tryGetStringByIndex(const char** value, s32 index) const;
    bool tryGetIntByIndex(be<s32>* value, s32 index) const;
    bool tryGetUIntByIndex(be<u32>* value, s32 index) const;
    bool tryGetFloatByIndex(be<f32>* value, s32 index) const;
    bool tryGetBoolByIndex(bool* value, s32 index) const;

    bool tryGetIterByKey(ByamlIter* iter, const char* key) const;
    bool tryGetStringByKey(const char** value, const char* key) const;
    bool tryGetIntByKey(be<s32>* value, const char* key) const;
    bool tryGetUIntByKey(be<u32>* value, const char* key) const;
    bool tryGetFloatByKey(be<f32>* value, const char* key) const;
    bool tryGetBoolByKey(bool* value, const char* key) const;

    bool tryConvertString(const char** value, const ByamlData* data) const;
    bool tryConvertInt(be<s32>* value, const ByamlData* data) const;
    bool tryConvertUInt(be<u32>* value, const ByamlData* data) const;
    bool tryConvertFloat(be<f32>* value, const ByamlData* data) const;
    bool tryConvertBool(bool* value, const ByamlData* data) const;

    bool isEqualData(const ByamlIter& other) const;

    // The iterator is returned through a caller-provided object.
    void getIterByIndex(ByamlIter* iter, s32 index) const;
    void getIterByKey(ByamlIter* iter, const char* key) const;

    static ByamlIter* constructEmpty(ByamlIter* self);
    static ByamlIter* constructNode(ByamlIter* self, const u8* data, const u8* rootNode);
    /// Constructs an iterator for the root node. The iterator is invalid if the file is malformed.
    static ByamlIter* construct(ByamlIter* self, const u8* data);
    static ByamlIter* constructCopy(ByamlIter* self, const ByamlIter* other);

  private:
    const ByamlHeader* getHeader() const;
    void getIterFromData(ByamlIter* iter, const ByamlData& data) const;

    gptr<const u8> mData = nullptr;
    gptr<const u8> mRootNode = nullptr;
};
BOTW_CHECK_SIZE(ByamlIter, 8);

} // namespace al
