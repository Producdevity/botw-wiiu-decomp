#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008b1ec[];

extern "C" void* fn_02346224(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1008b1ec>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02346288(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02346308(void*, void*) { return true; }

extern "C" unsigned data_104b9d4c;

extern "C" float data_104b9d50;

extern "C" float data_104b9d54;

extern "C" unsigned data_104b9d58;

extern "C" const float data_1008b1e4;

extern "C" const float data_1008b1e8;

extern "C" void fn_02346314() {
    sentinel_record::initialize<&data_104b9d4c, &data_104b9d50, &data_104b9d54, &data_104b9d58,
                                &data_1008b1e4, &data_1008b1e8>();
}

extern "C" bool fn_02346354(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02346360(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0234636c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02346378(void*) { return false; }

extern "C" bool fn_02346380(void*) { return false; }

extern "C" void fn_0234638c(void*) {}

extern "C" bool fn_02346390(void* p) { return false; }

extern "C" bool fn_02346398(void* p) { return false; }

extern "C" bool fn_023463a0(void*) { return true; }

extern "C" void fn_023463a8(void*) {}

extern "C" void* fn_023463ac(void*, void*) { return 0; }

extern "C" int fn_023463b4(const void*) { return 0; }

extern "C" bool fn_023463bc(void*, void*, void*) { return true; }

extern "C" void* fn_023463c4(const void*) { return 0; }

extern "C" bool fn_023463cc(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023463e0(void*) {}

extern "C" void* fn_023463e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023463f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fac, data_10489fb0, data_1008b1d4, Token,
                            data_10485ed4, data_10486d3c, data_1008b1c4, Token, data_10485ed0,
                            data_10486d38, data_1008b1b4);

extern "C" bool fn_023463f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
