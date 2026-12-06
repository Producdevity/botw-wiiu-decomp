#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025583a8(void*, const void*);

extern "C" unsigned char data_10117098[];

extern "C" void* fn_026e59e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(160);
        if (!storage)
            return storage;
    }
    fn_025583a8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10117098;
    return storage;
}

extern "C" bool fn_026e6358(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e6364(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e6370(void*) { return false; }

extern "C" bool fn_026e6378(void*) { return false; }

extern "C" bool fn_026e6380(void* p) { return true; }

extern "C" bool fn_026e6388(void* p) { return false; }

extern "C" bool fn_026e6390(void* p) { return false; }

extern "C" bool fn_026e6398(void*) { return true; }

extern "C" void fn_026e63a0(void*) {}

extern "C" int fn_026e63b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026e63b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026e63d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e63e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c7b4, data_1048c7b8, data_10116fe4, Pointer,
                            data_1048b8fc, data_1048b8f8, data_10116fc4, Pointer, data_10485ed8,
                            data_10486e88, data_10116fb4, Pointer, data_10485ed0, data_10486d38,
                            data_10116fa4);

extern "C" bool fn_026e63ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
