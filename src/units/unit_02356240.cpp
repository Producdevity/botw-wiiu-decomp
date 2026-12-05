#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008d524[];

extern "C" void* fn_02356034(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1008d524>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02356098(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023560ec(void*, void*) { return true; }

extern "C" void fn_02356238(void*) {}

extern "C" unsigned data_104bb2bc;

extern "C" float data_104bb2c0;

extern "C" float data_104bb2c4;

extern "C" unsigned data_104bb2c8;

extern "C" const float data_1008d51c;

extern "C" const float data_1008d520;

extern "C" void fn_02356240() {
    sentinel_record::initialize<&data_104bb2bc, &data_104bb2c0, &data_104bb2c4, &data_104bb2c8,
                                &data_1008d51c, &data_1008d520>();
}

extern "C" bool fn_02356280(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0235628c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02356298(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023562a4(void*) { return false; }

extern "C" bool fn_023562ac(void*) { return false; }

extern "C" bool fn_023562b4(void* p) { return true; }

extern "C" bool fn_023562bc(void* p) { return false; }

extern "C" bool fn_023562c4(void* p) { return false; }

extern "C" bool fn_023562cc(void*) { return true; }

extern "C" void fn_023562d4(void*) {}

extern "C" void* fn_023562d8(void*, void*) { return 0; }

extern "C" int fn_023562e0(const void*) { return 0; }

extern "C" bool fn_023562e8(void*, void*, void*) { return true; }

extern "C" void* fn_023562f0(const void*) { return 0; }

extern "C" bool fn_023562f8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0235630c(void*) {}

extern "C" void* fn_02356310(const void*, unsigned int) { return 0; }

extern "C" bool fn_02356318(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a064, data_1048a068, data_1008d4e0, Token,
                            data_10485ed4, data_10486d3c, data_1008d4d0, Token, data_10485ed0,
                            data_10486d38, data_1008d4c0);

extern "C" bool fn_02356320(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
