#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027a4718(void* p) { return true; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027a47d0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_030bb614((char*)object + 104, 2U);
        fn_030bb614((char*)object + 32, 2U);
        fn_037b7d90(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_027a483c(void* p) { return true; }

extern "C" bool fn_027a5e2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027a5e38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027a5e44(void* p) { return false; }

extern "C" bool fn_027a5e4c(void* p) { return false; }

extern "C" bool fn_027a5e54(void* p) { return true; }

extern "C" bool fn_027a5e5c(void* p) { return false; }

extern "C" bool fn_027a5e64(void* p) { return true; }

extern "C" int fn_027a5e7c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027a5e84(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027a5ea4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027a5eac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce64, data_1048ce60, data_1012f28c, Token,
                            data_10485ed8, data_10486e88, data_1012f27c, Token, data_10485ed0,
                            data_10486d38, data_1012f26c);

extern "C" bool fn_027a5eb8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
