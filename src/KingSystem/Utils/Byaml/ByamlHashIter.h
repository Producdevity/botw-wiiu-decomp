// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/mem.h"

namespace al {

struct ByamlData;
struct ByamlHashPair;

class ByamlHashIter {
  public:
    ByamlHashIter() = default;
    explicit ByamlHashIter(const u8* data) : mData(data) {}

    static ByamlHashIter* construct(ByamlHashIter* self, const u8* data);

    s32 getSize() const;
    const ByamlHashPair* getPairTable() const;
    bool getDataByIndex(ByamlData* data, s32 index) const;
    const ByamlHashPair* findPair(s32 key) const;
    bool getDataByKey(ByamlData* data, s32 key) const;
    const ByamlHashPair* getPairByIndex(s32 index) const;

  private:
    gptr<const u8> mData = nullptr;
};
BOTW_CHECK_SIZE(ByamlHashIter, 4);

} // namespace al
