#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028c5028(void*, const void*);

extern "C" unsigned char data_1015b130[];

extern "C" void* fn_028e3218(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_028c5028(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015b130;
    return storage;
}

extern "C" void fn_028c5388(void* object, unsigned flags);

extern "C" void fn_028e327c(void* object, unsigned flags) {
    teardown::destroy<fn_028c5388, 0, 0>(object, flags);
}

extern "C" bool fn_028e3954(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e3960(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e396c(void*) { return false; }

extern "C" bool fn_028e3974(void* p) { return true; }

extern "C" bool fn_028e397c(void* p) { return false; }

extern "C" bool fn_028e3984(void*) { return true; }

extern "C" int fn_028e3998(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028e39a0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028e39c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e39c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028e39d4(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db98, data_1048db9c, data_1015b0b0, Pointer,
                            data_1048dae0, data_1048dae4, data_1015b0a0, Pointer, data_10485ed8,
                            data_10486e88, data_1015b090, Pointer, data_10485ed0, data_10486d38,
                            data_1015b080);

extern "C" bool fn_028e39dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
