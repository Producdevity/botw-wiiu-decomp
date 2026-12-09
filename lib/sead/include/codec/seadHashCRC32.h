// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

class HashCRC32 {
  public:
    static void initialize();
    static u32 calcHash(const void* ptr, u32 length);
    static u32 calcStringHash(const char* str);
    static u32 calcHashWithContext(be<u32>* context, const void* ptr, u32 length);
    static u32 calcStringHashWithContext(be<u32>* context, const char* str);

  private:
    static constexpr u32 kTableAddr = 0x1054a64cu;
    static constexpr u32 kInitializedAddr = 0x1046c950u;
    static constexpr u32 kPolynomial = 0xEDB88320u;

    static be<u32>* table();
    static be<bool>& initialized();
};

} // namespace sead
