#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_022faf20(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022fa35c(void*, const void*);

extern "C" unsigned char data_1007d140[];

extern "C" void* fn_022faf60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_022fa35c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007d140;
    return storage;
}

extern "C" void fn_022fa430(void* object, unsigned flags);

extern "C" void fn_022fafc4(void* object, unsigned flags) {
    teardown::destroy<fn_022fa430, 0, 0>(object, flags);
}

extern "C" bool fn_022fb294(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fb2a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fb2ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fb2b8(void* p) { return false; }

extern "C" bool fn_022fb2c0(void* p) { return false; }

extern "C" bool fn_022fb2c8(void* p) { return true; }

extern "C" bool fn_022fb2d0(void* p) { return false; }

extern "C" bool fn_022fb2d8(void* p) { return false; }

extern "C" bool fn_022fb2e0(void* p) { return true; }

extern "C" bool fn_022fb2ec(void* p) { return false; }

extern "C" bool fn_022fb2f4(void* p) { return false; }

extern "C" bool fn_022fb2fc(void* p) { return true; }

extern "C" bool fn_022fb304(void* p) { return false; }

extern "C" bool fn_022fb324(void* p) { return false; }

extern "C" bool fn_022fb32c(void* p) { return true; }

extern "C" unsigned fn_022fb334(void* p) {
    char* object = (char*)p + 24;
    void* const* vtable = *(void* const* const*)((char*)p + 28);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489af0, data_10489aec, data_1007d114, Pointer,
                            data_10487558, data_1048755c, data_1007d104, Pointer, data_10485ed4,
                            data_10486d3c, data_1007d0f4, Pointer, data_10485ed0, data_10486d38,
                            data_1007d0e4);

extern "C" bool fn_022fb374(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
