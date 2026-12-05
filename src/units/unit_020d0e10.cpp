#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022fa430(void* object, unsigned flags);

extern "C" void fn_020d0ad4(void* object, unsigned flags) {
    teardown::destroy<fn_022fa430, 0, 0>(object, flags);
}

extern "C" unsigned char data_10019878[];

extern "C" unsigned char data_10019884[];

extern "C" unsigned char data_10019894[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022fac6c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_020d0d74(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022fac6c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10019878;
            fn_030e9b44(self, (char*)self + 44, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10019884;
        }
        fn_030e9be0(self, (char*)self + 48, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019878;
        key.string = (const char*)data_10019894;
    }
    fn_030e9d18(self, (char*)self + 52, &key);
}

extern "C" bool fn_020d0e64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d0e70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d0e7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d0e88(void* p) { return false; }

extern "C" bool fn_020d0e90(void* p) { return false; }

extern "C" bool fn_020d0e98(void* p) { return true; }

extern "C" bool fn_020d0ea0(void* p) { return false; }

extern "C" bool fn_020d0ea8(void* p) { return false; }

extern "C" bool fn_020d0eb0(void* p) { return true; }

extern "C" bool fn_020d0ebc(void* p) { return false; }

extern "C" bool fn_020d0ec4(void* p) { return false; }

extern "C" bool fn_020d0ecc(void* p) { return true; }

extern "C" bool fn_020d0ed4(void* p) { return false; }

extern "C" bool fn_020d0ef4(void* p) { return false; }

extern "C" bool fn_020d0efc(void* p) { return true; }

typedef void (*Action)(void*);

extern "C" unsigned fn_020d0f04(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487560, data_10487564, data_10019860, Pointer,
                            data_10487558, data_1048755c, data_10019850, Pointer, data_10485ed4,
                            data_10486d3c, data_10019840, Pointer, data_10485ed0, data_10486d38,
                            data_10019830);

extern "C" bool fn_020d0f44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
