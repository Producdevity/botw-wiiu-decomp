#include "botw/flag_byte.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a93c4[];

extern "C" void* fn_023f97e0(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_100a93c4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f9844(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f98c4(void*, void*) { return true; }

extern "C" bool fn_023f9924(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023f9930(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023f993c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023f9948(void*) { return false; }

extern "C" bool fn_023f9950(void*) { return false; }

extern "C" void fn_023f995c(void*) {}

extern "C" bool fn_023f9960(void* p) { return false; }

extern "C" bool fn_023f9968(void* p) { return false; }

extern "C" bool fn_023f9970(void*) { return true; }

extern "C" void fn_023f9978(void*) {}

extern "C" void* fn_023f997c(void*, void*) { return 0; }

extern "C" int fn_023f9984(const void*) { return 0; }

extern "C" bool fn_023f998c(void*, void*, void*) { return true; }

extern "C" void* fn_023f9994(const void*) { return 0; }

extern "C" bool fn_023f999c(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023f99b0(void*) {}

extern "C" void* fn_023f99b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f99c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a968, data_1048a96c, data_100a93ac, Token,
                            data_10485ed4, data_10486d3c, data_100a939c, Token, data_10485ed0,
                            data_10486d38, data_100a938c);

extern "C" bool fn_023f99c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
