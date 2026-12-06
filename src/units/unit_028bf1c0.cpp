#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028cab78(void*, const void*);

extern "C" unsigned char data_1015730c[];

extern "C" void* fn_028be900(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(536);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_028cab78(storage, a);
    *(const void**)((char*)storage + 12) = data_1015730c;
    *(unsigned char*)((char*)storage + 532) = 0;
    return storage;
}

extern "C" void fn_028cad88(void* object, unsigned flags);

extern "C" void fn_028be96c(void* object, unsigned flags) {
    teardown::destroy<fn_028cad88, 0, 0>(object, flags);
}

extern "C" bool fn_028bf4f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028bf500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028bf50c(void*) { return false; }

extern "C" bool fn_028bf514(void*) { return false; }

extern "C" bool fn_028bf51c(void* p) { return true; }

extern "C" bool fn_028bf524(void* p) { return false; }

extern "C" bool fn_028bf52c(void* p) { return false; }

extern "C" bool fn_028bf534(void*) { return true; }

extern "C" void fn_028bf53c(void*) {}

extern "C" int fn_028bf54c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028bf554(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028bf574(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028bf57c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028bf588(const unsigned char*) { return false; }

extern "C" bool fn_028bf594(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db34, data_1048db30, data_1015724c, Pointer,
                            data_1048daa0, data_1048daa4, data_1015722c, Pointer, data_10485ed8,
                            data_10486e88, data_1015721c, Pointer, data_10485ed0, data_10486d38,
                            data_1015720c);

extern "C" bool fn_028bf59c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
