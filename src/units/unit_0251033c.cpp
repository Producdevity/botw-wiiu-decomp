#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0290e0d0(void*, const void*);

extern "C" unsigned char data_100d4270[];

extern "C" void* fn_02510000(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(312);
        if (!storage)
            return storage;
    }
    fn_0290e0d0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100d4270;
    return storage;
}

extern "C" bool fn_02510564(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02510570(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0251057c(void*) { return false; }

extern "C" bool fn_02510584(void*) { return false; }

extern "C" bool fn_0251058c(void* p) { return true; }

extern "C" bool fn_02510594(void* p) { return false; }

extern "C" bool fn_0251059c(void*) { return true; }

extern "C" void fn_025105a4(void*) {}

extern "C" int fn_025105b4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025105bc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025105dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025105e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_100d4248[];

extern "C" char data_10263910[];

extern "C" bool fn_025105f0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d4248;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100d4188[];

extern "C" bool fn_0251069c(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d4188;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b610, data_1048b614, data_100d41e8, Pointer,
                            data_1048b608, data_1048b60c, data_100d41d8, Pointer, data_104892c8,
                            data_1048b1fc, data_100d41b8, Token, data_10485ed8, data_10486e88,
                            data_100d41a8, Token, data_10485ed0, data_10486d38, data_100d4198);

extern "C" bool fn_02510758(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
