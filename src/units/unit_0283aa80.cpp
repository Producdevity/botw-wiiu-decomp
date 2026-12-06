#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02838b48(void* p) { return 3; }

extern "C" bool fn_0283aad4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283aae0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283aaec(void* p) { return false; }

extern "C" bool fn_0283aaf4(void* p) { return false; }

extern "C" bool fn_0283aafc(void* p) { return true; }

extern "C" bool fn_0283ab04(void* p) { return false; }

extern "C" bool fn_0283ab0c(void* p) { return true; }

extern "C" int fn_0283ab24(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0283ab2c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0283ab4c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283ab54(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d4f0, data_1048d4f4, data_101422f4, Pointer,
                            data_1048d4c4, data_1048d4c8, data_101422b4, Pointer, data_10486fb0,
                            data_1048d4a0, data_101422a4, Token, data_10485ed8, data_10486e88,
                            data_10142294, Token, data_10485ed0, data_10486d38, data_10142284);

extern "C" bool fn_0283ab68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
