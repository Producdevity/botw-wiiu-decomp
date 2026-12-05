#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_022fba68(void* p) {
    char* object = (char*)p + 44;
    void* const* vtable = *(void* const* const*)((char*)p + 48);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_02000d78(void* object, unsigned flags);

extern "C" void fn_022fa430(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_022fbb20(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02000d78(static_cast<unsigned char*>(object) + 52, 2);
        fn_022fa430(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104b616c;

extern "C" float data_104b6170;

extern "C" float data_104b6174;

extern "C" unsigned data_104b6178;

extern "C" const float data_1007d434;

extern "C" const float data_1007d438;

extern "C" void fn_022fc2f8() {
    data_104b616c = 0;
    data_104b6170 = data_1007d434;
    data_104b6174 = data_1007d438;
    data_104b6178 = 0x8004efu;
}

extern "C" bool fn_022fc338(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022fc37c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fc388(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fc394(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fc3a0(void* p) { return false; }

extern "C" bool fn_022fc3a8(void* p) { return false; }

extern "C" bool fn_022fc3b0(void* p) { return true; }

extern "C" bool fn_022fc3b8(void* p) { return false; }

extern "C" bool fn_022fc3c0(void* p) { return false; }

extern "C" bool fn_022fc3c8(void* p) { return true; }

extern "C" bool fn_022fc3d4(void* p) { return false; }

extern "C" bool fn_022fc3dc(void* p) { return false; }

extern "C" bool fn_022fc3e4(void* p) { return true; }

extern "C" bool fn_022fc3ec(void* p) { return false; }

extern "C" bool fn_022fc40c(void* p) { return false; }

extern "C" bool fn_022fc5a4(void* p) { return true; }

extern "C" unsigned fn_022fc5ac(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489b00, data_10489afc, data_1007d3f0, Pointer,
                            data_10487558, data_1048755c, data_1007d3e0, Pointer, data_10485ed4,
                            data_10486d3c, data_1007d3d0, Pointer, data_10485ed0, data_10486d38,
                            data_1007d3c0);

extern "C" bool fn_022fc5ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
