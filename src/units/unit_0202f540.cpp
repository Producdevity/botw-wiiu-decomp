#include "botw/runtime_type_chain.h"

extern "C" void fn_02c12f58(void*);

extern "C" void fn_0310d100(void*);

namespace {
typedef void (*Method)(void*);

struct VtableBlockOwner {
    char unknown_0[0x68C];
    char block_68c[0x1C];
    Method* vtable;
    char unknown_6ac[0x17C];
    char block_828[1];
};
} // namespace

extern "C" void fn_0202edc4(void* object) {
    fn_0310d100(static_cast<VtableBlockOwner*>(object)->block_68c);
    static_cast<VtableBlockOwner*>(object)->vtable[49](
        static_cast<VtableBlockOwner*>(object)->block_68c);
    static_cast<VtableBlockOwner*>(object)->vtable[43](
        static_cast<VtableBlockOwner*>(object)->block_68c);
    fn_02c12f58(static_cast<VtableBlockOwner*>(object)->block_828);
}

extern "C" bool fn_0202f78c(void*) { return true; }

extern "C" bool fn_0202f7c8(void*) { return false; }

extern "C" const float data_10005e18;

extern "C" float fn_0202f80c(void* p) { return data_10005e18; }

extern "C" bool fn_0202f818(void*) { return false; }

extern "C" bool fn_0202f820(void*) { return false; }

extern "C" bool fn_0202f82c(void*) { return false; }

extern "C" bool fn_0202f834(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486b18, data_10486b14, data_10005de8, Pointer,
                            data_10486b10, data_10486b0c, data_10005da0, Pointer, data_10485cd8,
                            data_10485cdc, data_10005d90, Pointer, data_10485cd0, data_10485cd4,
                            data_10005d80);

extern "C" bool fn_0202f984(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
