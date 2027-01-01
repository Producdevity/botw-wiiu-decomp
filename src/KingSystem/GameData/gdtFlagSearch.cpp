#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"

namespace ksys::gdt {

namespace {

u32 getFlagHash(const sead::PtrArrayImpl* flags, u32 index) {
    constexpr u32 cGetHashVtableOffset = 0x14;
    const u8* flag = nullptr;
    if (index < static_cast<u32>(static_cast<s32>(flags->mPtrNum)))
        flag = static_cast<const u8*>(static_cast<const void*>(flags->mPtrs[index]));
    const u8* vtable = *reinterpret_cast<const gptr<const u8>*>(flag);
    return botw::abi::call<u32>(*reinterpret_cast<const be<u32>*>(vtable + cGetHashVtableOffset),
                                flag);
}

} // namespace

/// Finds a flag by the hash of its name. Flags are sorted by their hash.
s32 findFlagIndex(const sead::PtrArrayImpl* flags, u32 hash) {
    s32 lower = 0;
    s32 upper = flags->mPtrNum - 1;
    while (lower < upper) {
        const s32 middle = (lower + upper) / 2;
        if (getFlagHash(flags, static_cast<u32>(middle)) == hash)
            return middle;
        if (getFlagHash(flags, static_cast<u32>(middle)) < hash)
            lower = middle + 1;
        else
            upper = middle;
    }
    return getFlagHash(flags, static_cast<u32>(lower)) == hash ? lower : -1;
}

/// Reads a boolean flag from the flag buffer that starts at offset 4 of the parameter object.
u32 getBoolFlag(const u8* params, u8* value, s32 index, u32 check_permissions) {
    constexpr u32 cReadBoolAddr = 0x03234a64u;
    return botw::abi::tail_call<u32>(cReadBoolAddr, value, params + 4, index, check_permissions);
}

BOTW_EXPORT(0x03208cd4, &findFlagIndex);
BOTW_EXPORT(0x0320f994, &getBoolFlag);

} // namespace ksys::gdt
