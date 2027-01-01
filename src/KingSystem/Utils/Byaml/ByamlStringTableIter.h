// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/mem.h"

namespace al {

class ByamlStringTableIter {
  public:
    ByamlStringTableIter() = default;
    explicit ByamlStringTableIter(const u8* data) : mData(data) {}

    static ByamlStringTableIter* construct(ByamlStringTableIter* self, const u8* data);

    s32 getSize() const;
    const be<u32>* getAddressTable() const;
    u32 getStringAddress(s32 index) const;
    const char* getString(s32 index) const;
    u32 getEndAddress() const;
    s32 findStringIndex(const char* str) const;

  private:
    gptr<const u8> mData = nullptr;
};
BOTW_CHECK_SIZE(ByamlStringTableIter, 4);

} // namespace al
