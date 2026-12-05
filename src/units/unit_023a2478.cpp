#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009a6c4[];

extern "C" void* fn_023a22ec(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009a6c4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a2350(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a23a4(void*, void*) { return true; }

extern "C" void fn_023a2470(void*) {}

extern "C" unsigned data_104bf57c;

extern "C" float data_104bf580;

extern "C" float data_104bf584;

extern "C" unsigned data_104bf588;

extern "C" const float data_1009a6bc;

extern "C" const float data_1009a6c0;

extern "C" void fn_023a2478() {
    sentinel_record::initialize<&data_104bf57c, &data_104bf580, &data_104bf584, &data_104bf588,
                                &data_1009a6bc, &data_1009a6c0>();
}

extern "C" bool fn_023a24b8(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023a24c4(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023a24d0(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023a24dc(void*) { return false; }

extern "C" bool fn_023a24e4(void*) { return false; }

extern "C" bool fn_023a24ec(void* p) { return true; }

extern "C" bool fn_023a24f4(void* p) { return false; }

extern "C" bool fn_023a24fc(void* p) { return false; }

extern "C" bool fn_023a2504(void*) { return true; }

extern "C" void fn_023a250c(void*) {}

extern "C" void* fn_023a2510(void*, void*) { return 0; }

extern "C" int fn_023a2518(const void*) { return 0; }

extern "C" bool fn_023a2520(void*, void*, void*) { return true; }

extern "C" void* fn_023a2528(const void*) { return 0; }

extern "C" bool fn_023a2530(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023a2544(void*) {}

extern "C" void* fn_023a2548(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a2550(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4ac, data_1048a4b0, data_1009a6ac, Token,
                            data_10485ed4, data_10486d3c, data_1009a69c, Token, data_10485ed0,
                            data_10486d38, data_1009a68c);

extern "C" bool fn_023a2558(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
