#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02574ce8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02574cf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02574d00(void* p) { return false; }

extern "C" bool fn_02574d08(void* p) { return false; }

extern "C" bool fn_02574d10(void* p) { return true; }

extern "C" bool fn_02574d18(void* p) { return false; }

extern "C" bool fn_02574d20(void* p) { return true; }

extern "C" unsigned fn_02574d38(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" void* fn_02574d40(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02574d60(void* p) { return false; }

extern "C" bool fn_02574d74(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048badc, data_1048bae0, data_100e2c90, Pointer,
                            data_1048baa8, data_1048baac, data_100e2c80, Pointer, data_1048b8dc,
                            data_1048b8d8, data_100e2c10, Token, data_10485ed8, data_10486e88,
                            data_100e2c00, Token, data_10485ed0, data_10486d38, data_100e2bf0);

extern "C" bool fn_02574d7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
