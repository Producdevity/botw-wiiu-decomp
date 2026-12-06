#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02651734(void* p) { return false; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0265173c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_026521d0(void* object, unsigned flags);

extern "C" void fn_02651c20(void* object, unsigned flags) {
    teardown::destroy<fn_026521d0, 0, 0>(object, flags);
}

extern "C" bool fn_02651fdc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02651fe8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02651ff4(void* p) { return false; }

extern "C" bool fn_02651ffc(void* p) { return false; }

extern "C" bool fn_02652004(void* p) { return true; }

extern "C" bool fn_0265200c(void* p) { return false; }

extern "C" bool fn_02652014(void* p) { return false; }

extern "C" bool fn_0265201c(void* p) { return true; }

extern "C" int fn_02652034(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0265203c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0265205c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02652064(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c1e8, data_1048c1ec, data_10100698, Pointer,
                            data_1048b7a8, data_1048b7ac, data_10100630, Pointer, data_10485ed8,
                            data_10486e88, data_10100620, Pointer, data_10485ed0, data_10486d38,
                            data_10100610);

extern "C" bool fn_02652070(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
