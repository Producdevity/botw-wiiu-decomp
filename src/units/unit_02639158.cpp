#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0xA8);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02637fd4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_02b29d28(void* object);

extern "C" int fn_02638124(void* object) { return fn_02b29d28(*(void**)object); }

extern "C" bool fn_026393a0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02639514(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02639520(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0263952c(void* p) { return false; }

extern "C" bool fn_02639534(void* p) { return false; }

extern "C" bool fn_0263953c(void* p) { return true; }

extern "C" bool fn_02639544(void* p) { return false; }

extern "C" bool fn_0263954c(void* p) { return false; }

extern "C" bool fn_02639554(void* p) { return true; }

extern "C" int fn_026396b8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026396c0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026396e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026396e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c120, data_1048c11c, data_100fcb28, Token,
                            data_10485ed8, data_10486e88, data_100fcb18, Token, data_10485ed0,
                            data_10486d38, data_100fcb08);

extern "C" bool fn_026396f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
