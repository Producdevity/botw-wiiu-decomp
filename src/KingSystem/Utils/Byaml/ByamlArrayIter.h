// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/mem.h"

namespace al {

struct ByamlData;

class ByamlArrayIter {
  public:
    ByamlArrayIter() = default;
    explicit ByamlArrayIter(const u8* data) : mData(data) {}

    static ByamlArrayIter* construct(ByamlArrayIter* self, const u8* data);

    s32 getSize() const;
    const u8* getTypeTable() const;
    const be<u32>* getDataTable() const;
    bool getDataByIndex(ByamlData* data, s32 index) const;

  private:
    gptr<const u8> mData = nullptr;
};
BOTW_CHECK_SIZE(ByamlArrayIter, 4);

} // namespace al
