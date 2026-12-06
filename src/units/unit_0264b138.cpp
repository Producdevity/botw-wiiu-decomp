#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_026497f0(int value, int index) { return index; }

extern "C" bool fn_0264b46c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0264b478(void* p) { return false; }

extern "C" bool fn_0264b480(void* p) { return false; }

extern "C" bool fn_0264b488(void* p) { return true; }

extern "C" bool fn_0264b490(void* p) { return false; }

extern "C" bool fn_0264b498(void* p) { return false; }

extern "C" bool fn_0264b4a0(void* p) { return true; }

extern "C" int fn_0264b4b8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0264b4c0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0264b4e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0264b4e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" int fn_0264b4f4(int value, int index) { return index; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c190, data_1048c194, data_100ff3d0, Pointer,
                            data_1048c188, data_1048c18c, data_100ff3c0, Pointer, data_10485ed8,
                            data_10486e88, data_100ff3b0, Pointer, data_10485ed0, data_10486d38,
                            data_100ff3a0);

extern "C" bool fn_0264b4fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
