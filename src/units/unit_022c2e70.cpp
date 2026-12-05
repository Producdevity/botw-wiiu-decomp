#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10074dcc[];

extern "C" void* fn_022c2d18(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10074dcc>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c2d7c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022c2dd0(void*, void*) { return true; }

extern "C" void fn_022c2e68(void*) {}

extern "C" unsigned data_104b3bfc;

extern "C" float data_104b3c00;

extern "C" float data_104b3c04;

extern "C" unsigned data_104b3c08;

extern "C" const float data_10074dc4;

extern "C" const float data_10074dc8;

extern "C" void fn_022c2e70() {
    sentinel_record::initialize<&data_104b3bfc, &data_104b3c00, &data_104b3c04, &data_104b3c08,
                                &data_10074dc4, &data_10074dc8>();
}

extern "C" bool fn_022c2eb0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_022c2ebc(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_022c2ec8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_022c2ed4(void*) { return false; }

extern "C" bool fn_022c2edc(void*) { return false; }

extern "C" bool fn_022c2ee4(void* p) { return true; }

extern "C" bool fn_022c2eec(void* p) { return false; }

extern "C" bool fn_022c2ef4(void* p) { return false; }

extern "C" bool fn_022c2efc(void*) { return true; }

extern "C" void fn_022c2f04(void*) {}

extern "C" void* fn_022c2f08(void*, void*) { return 0; }

extern "C" int fn_022c2f10(const void*) { return 0; }

extern "C" bool fn_022c2f18(void*, void*, void*) { return true; }

extern "C" void* fn_022c2f20(const void*) { return 0; }

extern "C" bool fn_022c2f28(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_022c2f3c(void*) {}

extern "C" void* fn_022c2f40(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c2f48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048980c, data_10489810, data_10074da8, Token,
                            data_10485ed4, data_10486d3c, data_10074d98, Token, data_10485ed0,
                            data_10486d38, data_10074d88);

extern "C" bool fn_022c2f50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
