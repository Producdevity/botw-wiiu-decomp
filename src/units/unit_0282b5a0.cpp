#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028249c8(void* object, unsigned flags);

extern "C" void fn_0282af60(void* object, unsigned flags) {
    teardown::destroy<fn_028249c8, 0, 0>(object, flags);
}

extern "C" bool fn_0282b7c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0282b7d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0282b7e0(void* p) { return false; }

extern "C" bool fn_0282b7e8(void* p) { return false; }

extern "C" bool fn_0282b7f0(void* p) { return true; }

extern "C" bool fn_0282b7f8(void* p) { return false; }

extern "C" bool fn_0282b800(void* p) { return false; }

extern "C" bool fn_0282b808(void* p) { return true; }

extern "C" int fn_0282b820(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0282b828(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0282b848(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282b850(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d410, data_1048d414, data_1013fe58, Pointer,
                            data_1048d3f8, data_1048d3fc, data_1013fe28, Pointer, data_10485ed8,
                            data_10486e88, data_1013fe18, Pointer, data_10485ed0, data_10486d38,
                            data_1013fe08);

extern "C" bool fn_0282b85c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
