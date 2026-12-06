#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02614c9c(void* object, unsigned flags);

extern "C" void fn_028e9880(void* object, unsigned flags) {
    teardown::destroy<fn_02614c9c, 0, 0>(object, flags);
}

extern "C" bool fn_028ea4cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ea4d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ea4e4(void* p) { return false; }

extern "C" bool fn_028ea4ec(void* p) { return false; }

extern "C" bool fn_028ea4f4(void* p) { return true; }

extern "C" bool fn_028ea4fc(void* p) { return false; }

extern "C" bool fn_028ea504(void* p) { return true; }

extern "C" int fn_028ea51c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028ea524(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028ea544(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ea54c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dbe0, data_1048dbe4, data_1015c26c, Pointer,
                            data_1048bf8c, data_1048bf90, data_1015c25c, Pointer, data_1048b260,
                            data_1048b25c, data_1015c24c, Token, data_10485ed8, data_10486e88,
                            data_1015c23c, Token, data_10485ed0, data_10486d38, data_1015c21c);

extern "C" bool fn_028ea55c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
