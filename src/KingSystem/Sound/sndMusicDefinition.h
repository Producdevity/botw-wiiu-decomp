// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"

namespace ksys::snd {

class MusicDefinition {
  public:
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;
};

} // namespace ksys::snd
