// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

class Base64 {
  public:
    static void encode(char* dst, const void* src, u32 length, bool url_safe);
};

} // namespace sead
