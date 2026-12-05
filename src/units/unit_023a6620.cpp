#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009b5d0[];

extern "C" void* fn_023a6540(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009b5d0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a65a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a6614(void*, void*) { return true; }

extern "C" unsigned data_104bf894;

extern "C" float data_104bf898;

extern "C" float data_104bf89c;

extern "C" unsigned data_104bf8a0;

extern "C" const float data_1009b5c8;

extern "C" const float data_1009b5cc;

extern "C" void fn_023a6620() {
    sentinel_record::initialize<&data_104bf894, &data_104bf898, &data_104bf89c, &data_104bf8a0,
                                &data_1009b5c8, &data_1009b5cc>();
}

extern "C" bool fn_023a6660(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023a666c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023a6678(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023a6684(void*) { return false; }

extern "C" bool fn_023a668c(void*) { return false; }

extern "C" void fn_023a6698(void*) {}

extern "C" bool fn_023a669c(void* p) { return false; }

extern "C" bool fn_023a66a4(void* p) { return false; }

extern "C" bool fn_023a66ac(void*) { return true; }

extern "C" void fn_023a66b4(void*) {}

extern "C" void* fn_023a66b8(void*, void*) { return 0; }

extern "C" int fn_023a66c0(const void*) { return 0; }

extern "C" bool fn_023a66c8(void*, void*, void*) { return true; }

extern "C" void* fn_023a66d0(const void*) { return 0; }

extern "C" bool fn_023a66d8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023a66ec(void*) {}

extern "C" void* fn_023a66f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a66fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4f4, data_1048a4f8, data_1009b5b8, Token,
                            data_10485ed4, data_10486d3c, data_1009b5a8, Token, data_10485ed0,
                            data_10486d38, data_1009b598);

extern "C" bool fn_023a6704(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
