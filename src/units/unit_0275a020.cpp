#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104e2ae0;

extern "C" float data_104e2ae4;

extern "C" float data_104e2ae8;

extern "C" unsigned data_104e2aec;

extern "C" const float data_101259e8;

extern "C" const float data_101259ec;

extern "C" void fn_0275a020() {
    data_104e2ae0 = 0;
    data_104e2ae4 = data_101259e8;
    data_104e2ae8 = data_101259ec;
    data_104e2aec = 0x8004efu;
}

extern "C" bool fn_0275a060(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275a06c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0275a078(void* p) { return false; }

extern "C" bool fn_0275a080(void* p) { return false; }

extern "C" bool fn_0275a088(void* p) { return true; }

extern "C" bool fn_0275a090(void* p) { return false; }

extern "C" bool fn_0275a098(void* p) { return true; }

extern "C" int fn_0275a0b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0275a0b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0275a0d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275a0e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cbd8, data_1048cbdc, data_10125960, Pointer,
                            data_1048cbc8, data_1048cbcc, data_10125950, Pointer, data_1048cbc0,
                            data_1048cbc4, data_10125940, Token, data_10485ed8, data_10486e88,
                            data_10125930, Token, data_10485ed0, data_10486d38, data_10125920);

extern "C" bool fn_0275a0ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
