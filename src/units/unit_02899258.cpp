#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898bec(void*, const void*);

extern "C" unsigned char data_101518a8[];

extern "C" void* fn_02899184(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02898bec(storage, arg);
    *(const void**)((char*)storage + 12) = data_101518a8;
    return storage;
}

extern "C" void fn_02898c5c(void* object, unsigned flags);

extern "C" void fn_028991e8(void* object, unsigned flags) {
    teardown::destroy<fn_02898c5c, 0, 0>(object, flags);
}

extern "C" bool fn_028992ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028992b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028992c4(void*) { return false; }

extern "C" bool fn_028992cc(void*) { return false; }

extern "C" bool fn_028992d4(void* p) { return true; }

extern "C" bool fn_028992dc(void* p) { return false; }

extern "C" bool fn_028992e4(void* p) { return false; }

extern "C" bool fn_028992ec(void*) { return true; }

extern "C" void fn_028992f4(void*) {}

extern "C" int fn_02899304(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0289930c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0289932c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02899334(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d9d8, data_1048d9dc, data_10151890, Pointer,
                            data_1048d9c8, data_1048d9cc, data_10151880, Pointer, data_10485ed8,
                            data_10486e88, data_10151870, Pointer, data_10485ed0, data_10486d38,
                            data_10151860);

extern "C" bool fn_02899340(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
