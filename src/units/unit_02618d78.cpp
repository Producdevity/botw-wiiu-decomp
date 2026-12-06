#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025918dc(void*, const void*);

extern "C" unsigned char data_100f7a9c[];

extern "C" void* fn_02618854(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    fn_025918dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f7a9c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026188b8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" float* fn_0294ecd8(int handle);

extern "C" void fn_02618bfc(void* object) { fn_0294ecd8(*(int*)object); }

extern "C" bool fn_02618dcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02618dd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02618de4(void*) { return false; }

extern "C" bool fn_02618dec(void*) { return false; }

extern "C" bool fn_02618df4(void* p) { return true; }

extern "C" bool fn_02618dfc(void* p) { return false; }

extern "C" bool fn_02618e04(void* p) { return false; }

extern "C" bool fn_02618e0c(void*) { return true; }

extern "C" void fn_02618e14(void*) {}

extern "C" int fn_02618e24(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02618e2c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02618e4c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02618e54(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_100f7a1c[];

extern "C" char data_10263910[];

extern "C" bool fn_02618e60(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100f7a1c;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_02618e9c(void* p) { return true; }

extern "C" bool fn_02618ea4(void* p) { return false; }

extern "C" bool fn_02618eac(void* p) { return false; }

extern "C" bool fn_02618eb4(void* p) { return false; }

extern "C" bool fn_02618ebc(void* p) { return false; }

extern "C" bool fn_02618ec4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b5e8, data_1048b5ec, data_100f7a64, Pointer,
                            data_1048b5e0, data_1048b5e4, data_100f7a44, Pointer, data_10485ed8,
                            data_10486e88, data_100f7a34, Pointer, data_10485ed0, data_10486d38,
                            data_100f7a24);

extern "C" bool fn_02618ecc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
