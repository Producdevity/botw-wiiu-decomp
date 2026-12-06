#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032d8154(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_032d81a8(void* p) { return true; }

extern "C" bool fn_032d8c08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d8c14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d8c20(void* p) { return false; }

extern "C" bool fn_032d8c28(void* p) { return false; }

extern "C" bool fn_032d8c30(void* p) { return true; }

extern "C" bool fn_032d8c38(void* p) { return false; }

extern "C" bool fn_032d8c40(void* p) { return true; }

extern "C" int fn_032d8c58(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_032d8c60(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_032d8c80(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032d8c88(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104901c4, data_10492d2c, data_102aa110, Pointer,
                            data_104901c0, data_10492d28, data_102aa100, Pointer, data_10485ed8,
                            data_10486e88, data_102aa0f0, Pointer, data_10485ed0, data_10486d38,
                            data_102aa0e0);

extern "C" bool fn_032d8c94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
