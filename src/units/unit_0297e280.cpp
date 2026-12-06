#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0297c644(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0297c698(void* p) { return true; }

extern "C" unsigned fn_0297e230(void* p) { return *(unsigned*)((char*)p + 188); }

extern "C" unsigned fn_0297e238(void* p) { return *(unsigned*)(*(char**)((char*)p + 36) + 0); }

extern "C" char data_10173580[];

extern "C" char data_10263910[];

extern "C" bool fn_0297e244(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10173580;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_0297e400(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0297e40c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0297e418(void* p) { return false; }

extern "C" bool fn_0297e420(void* p) { return false; }

extern "C" bool fn_0297e428(void* p) { return true; }

extern "C" bool fn_0297e430(void* p) { return false; }

extern "C" bool fn_0297e438(void* p) { return true; }

extern "C" int fn_0297e450(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0297e458(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0297e478(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0297e480(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a784, data_1048b7c8, data_101732a0, Token,
                            data_10485ed8, data_10486e88, data_10173290, Token, data_10485ed0,
                            data_10486d38, data_10173280);

extern "C" bool fn_0297e48c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
