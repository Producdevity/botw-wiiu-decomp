#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100323bc[];

extern "C" void* fn_02161b60(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_100323bc>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02161bc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02161c34(void*, void*) { return true; }

extern "C" unsigned data_104a31fc;

extern "C" float data_104a3200;

extern "C" float data_104a3204;

extern "C" unsigned data_104a3208;

extern "C" const float data_100323b4;

extern "C" const float data_100323b8;

extern "C" void fn_02161c40() {
    sentinel_record::initialize<&data_104a31fc, &data_104a3200, &data_104a3204, &data_104a3208,
                                &data_100323b4, &data_100323b8>();
}

extern "C" bool fn_02161c80(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02161c8c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02161c98(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02161ca4(void*) { return false; }

extern "C" bool fn_02161cac(void*) { return false; }

extern "C" void fn_02161cb8(void*) {}

extern "C" bool fn_02161cbc(void* p) { return false; }

extern "C" bool fn_02161cc4(void* p) { return false; }

extern "C" bool fn_02161ccc(void*) { return true; }

extern "C" void fn_02161cd4(void*) {}

extern "C" void* fn_02161cd8(void*, void*) { return 0; }

extern "C" int fn_02161ce0(const void*) { return 0; }

extern "C" bool fn_02161ce8(void*, void*, void*) { return true; }

extern "C" void* fn_02161cf0(const void*) { return 0; }

extern "C" bool fn_02161cf8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02161d0c(void*) {}

extern "C" void* fn_02161d10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02161d1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f00, data_10487f04, data_100323a4, Token,
                            data_10485ed4, data_10486d3c, data_10032394, Token, data_10485ed0,
                            data_10486d38, data_10032384);

extern "C" bool fn_02161d24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
