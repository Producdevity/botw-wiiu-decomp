#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10041518[];

extern "C" void* fn_021b7c08(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10041518>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b7c6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b7cf4(void*, void*) { return true; }

extern "C" unsigned data_104a94a4;

extern "C" float data_104a94a8;

extern "C" float data_104a94ac;

extern "C" unsigned data_104a94b0;

extern "C" const float data_10041510;

extern "C" const float data_10041514;

extern "C" void fn_021b7d00() {
    sentinel_record::initialize<&data_104a94a4, &data_104a94a8, &data_104a94ac, &data_104a94b0,
                                &data_10041510, &data_10041514>();
}

extern "C" bool fn_021b7d40(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021b7d4c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021b7d58(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021b7d64(void*) { return false; }

extern "C" bool fn_021b7d6c(void*) { return false; }

extern "C" void fn_021b7d78(void*) {}

extern "C" bool fn_021b7d7c(void* p) { return false; }

extern "C" bool fn_021b7d84(void* p) { return false; }

extern "C" bool fn_021b7d8c(void*) { return true; }

extern "C" void fn_021b7d94(void*) {}

extern "C" void* fn_021b7d98(void*, void*) { return 0; }

extern "C" int fn_021b7da0(const void*) { return 0; }

extern "C" bool fn_021b7da8(void*, void*, void*) { return true; }

extern "C" void* fn_021b7db0(const void*) { return 0; }

extern "C" bool fn_021b7db8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021b7dcc(void*) {}

extern "C" void* fn_021b7dd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b7ddc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884a4, data_104884a8, data_10041500, Token,
                            data_10485ed4, data_10486d3c, data_100414f0, Token, data_10485ed0,
                            data_10486d38, data_100414e0);

extern "C" bool fn_021b7de4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
