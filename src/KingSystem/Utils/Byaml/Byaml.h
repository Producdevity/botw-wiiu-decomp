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

    bool isValid() const;
    bool isTypeHash() const;
    bool isTypeArray() const;
    bool isTypeContainer() const;
    s32 getKeyIndex(const char* key) const;
    bool isExistKey(const char* key) const;
    s32 getSize() const;

    bool getByamlDataByKey(ByamlData* data, const char* key) const;
    bool tryGetStringByKey(const char** value, const char* key) const;

    bool tryConvertString(const char** value, const ByamlData* data) const;
    bool tryConvertInt(be<s32>* value, const ByamlData* data) const;
    bool tryConvertUInt(be<u32>* value, const ByamlData* data) const;
    bool tryConvertFloat(be<f32>* value, const ByamlData* data) const;
    bool tryConvertBool(bool* value, const ByamlData* data) const;

    bool isEqualData(const ByamlIter& other) const;

  private:
    const ByamlHeader* getHeader() const;

    gptr<const u8> mData = nullptr;
    gptr<const u8> mRootNode = nullptr;
};
BOTW_CHECK_SIZE(ByamlIter, 8);

} // namespace al
