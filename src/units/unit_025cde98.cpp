#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d15e4(void*, const void*);

extern "C" unsigned char data_100ee42c[];

extern "C" void* fn_025cdce4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_025d15e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ee42c;
    return storage;
}

extern "C" void fn_025d176c(void* object, unsigned flags);

extern "C" void fn_025cdd48(void* object, unsigned flags) {
    teardown::destroy<fn_025d176c, 0, 0>(object, flags);
}

extern "C" bool fn_025ce0c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ce0cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ce0d8(void*) { return false; }

extern "C" bool fn_025ce0e0(void*) { return false; }

extern "C" bool fn_025ce0e8(void* p) { return true; }

extern "C" bool fn_025ce0f0(void* p) { return false; }

extern "C" bool fn_025ce0f8(void* p) { return false; }

extern "C" bool fn_025ce100(void*) { return true; }

extern "C" void fn_025ce108(void*) {}

extern "C" int fn_025ce118(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025ce120(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025ce140(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ce148(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bd8c, data_1048bd90, data_100ee3d8, Pointer,
                            data_1048bd84, data_1048bd88, data_100ee3b8, Pointer, data_10485ed8,
                            data_10486e88, data_100ee3a8, Pointer, data_10485ed0, data_10486d38,
                            data_100ee398);

extern "C" bool fn_025ce154(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
