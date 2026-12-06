#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_100fe87c[];

extern "C" void* fn_02644950(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025a0360(storage, a);
    *(const void**)((char*)storage + 12) = data_100fe87c;
    *(unsigned char*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026449bc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02644a10(void*, void*) { return true; }

extern "C" int fn_02644fa0(void* object) {
    *(unsigned char*)((char*)object + 60) = 1;
    return 0;
}

extern "C" bool fn_026451e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026451f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02645200(void*) { return false; }

extern "C" bool fn_02645208(void*) { return false; }

extern "C" bool fn_02645210(void* p) { return true; }

extern "C" bool fn_02645218(void* p) { return false; }

extern "C" bool fn_02645220(void* p) { return false; }

extern "C" bool fn_02645228(void*) { return true; }

extern "C" void fn_02645230(void*) {}

extern "C" int fn_02645240(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02645248(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02645268(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02645270(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c160, data_1048c164, data_100fe7d4, Pointer,
                            data_1048b1d4, data_1048b1d8, data_100fe774, Pointer, data_10485ed8,
                            data_10486e88, data_100fe764, Pointer, data_10485ed0, data_10486d38,
                            data_100fe754);

extern "C" bool fn_0264527c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
