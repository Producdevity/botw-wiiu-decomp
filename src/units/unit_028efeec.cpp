#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_1015d414[];

extern "C" void* fn_028efbc8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_025a0360(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015d414;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028efc2c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028efc80(void*, void*) { return true; }

extern "C" bool fn_028f0114(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028f0120(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028f012c(void*) { return false; }

extern "C" bool fn_028f0134(void*) { return false; }

extern "C" bool fn_028f013c(void* p) { return true; }

extern "C" bool fn_028f0144(void* p) { return false; }

extern "C" bool fn_028f014c(void* p) { return false; }

extern "C" bool fn_028f0154(void*) { return true; }

extern "C" void fn_028f015c(void*) {}

extern "C" int fn_028f016c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028f0174(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028f0194(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028f019c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028f01a8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dc30, data_1048dc34, data_1015d378, Pointer,
                            data_1048b1d4, data_1048b1d8, data_1015d368, Pointer, data_10485ed8,
                            data_10486e88, data_1015d358, Pointer, data_10485ed0, data_10486d38,
                            data_1015d348);

extern "C" bool fn_028f01b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
