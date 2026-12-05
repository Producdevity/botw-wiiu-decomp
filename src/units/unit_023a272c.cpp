#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009a804[];

extern "C" void* fn_023a2614(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009a804>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a2678(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a2720(void*, void*) { return true; }

extern "C" unsigned data_104bf58c;

extern "C" float data_104bf590;

extern "C" float data_104bf594;

extern "C" unsigned data_104bf598;

extern "C" const float data_1009a7fc;

extern "C" const float data_1009a800;

extern "C" void fn_023a272c() {
    sentinel_record::initialize<&data_104bf58c, &data_104bf590, &data_104bf594, &data_104bf598,
                                &data_1009a7fc, &data_1009a800>();
}

extern "C" bool fn_023a276c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023a2778(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023a2784(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023a2790(void*) { return false; }

extern "C" bool fn_023a2798(void*) { return false; }

extern "C" void fn_023a27a4(void*) {}

extern "C" bool fn_023a27a8(void* p) { return false; }

extern "C" bool fn_023a27b0(void* p) { return false; }

extern "C" bool fn_023a27b8(void*) { return true; }

extern "C" void fn_023a27c0(void*) {}

extern "C" void* fn_023a27c4(void*, void*) { return 0; }

extern "C" int fn_023a27cc(const void*) { return 0; }

extern "C" bool fn_023a27d4(void*, void*, void*) { return true; }

extern "C" void* fn_023a27dc(const void*) { return 0; }

extern "C" bool fn_023a27e4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023a27f8(void*) {}

extern "C" void* fn_023a27fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a2808(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4b4, data_1048a4b8, data_1009a7e4, Token,
                            data_10485ed4, data_10486d3c, data_1009a7d4, Token, data_10485ed0,
                            data_10486d38, data_1009a7c4);

extern "C" bool fn_023a2810(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
