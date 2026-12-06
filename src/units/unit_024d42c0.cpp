#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024da398(void* object, unsigned flags);

extern "C" void fn_024d1a78(void* object, unsigned flags) {
    teardown::destroy<fn_024da398, 0, 0>(object, flags);
}

extern "C" char data_100c9e68[];

extern "C" char data_10263910[];

extern "C" bool fn_024d4284(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100c9e68;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_024d4314(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024d4358(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024d44cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024d44d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024d44e4(void* p) { return false; }

extern "C" bool fn_024d44ec(void* p) { return false; }

extern "C" bool fn_024d44f4(void* p) { return true; }

extern "C" bool fn_024d44fc(void* p) { return false; }

extern "C" bool fn_024d4504(void* p) { return false; }

extern "C" bool fn_024d450c(void* p) { return true; }

extern "C" int fn_024d4800(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024d4808(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024d4828(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024d4830(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b2a8, data_1048b2a4, data_100c9c98, Pointer,
                            data_1048b2a0, data_1048b29c, data_100c9c88, Pointer, data_10485ed8,
                            data_10486e88, data_100c9c78, Pointer, data_10485ed0, data_10486d38,
                            data_100c9c68);

extern "C" bool fn_024d483c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
