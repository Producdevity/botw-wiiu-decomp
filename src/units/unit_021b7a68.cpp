#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100413e0[];

extern "C" void* fn_021b7970(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_100413e0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b79d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b7a5c(void*, void*) { return true; }

extern "C" unsigned data_104a9494;

extern "C" float data_104a9498;

extern "C" float data_104a949c;

extern "C" unsigned data_104a94a0;

extern "C" const float data_100413d8;

extern "C" const float data_100413dc;

extern "C" void fn_021b7a68() {
    sentinel_record::initialize<&data_104a9494, &data_104a9498, &data_104a949c, &data_104a94a0,
                                &data_100413d8, &data_100413dc>();
}

extern "C" bool fn_021b7aa8(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021b7ab4(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021b7ac0(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021b7acc(void*) { return false; }

extern "C" bool fn_021b7ad4(void*) { return false; }

extern "C" void fn_021b7ae0(void*) {}

extern "C" bool fn_021b7ae4(void* p) { return false; }

extern "C" bool fn_021b7aec(void* p) { return false; }

extern "C" bool fn_021b7af4(void*) { return true; }

extern "C" void fn_021b7afc(void*) {}

extern "C" void* fn_021b7b00(void*, void*) { return 0; }

extern "C" int fn_021b7b08(const void*) { return 0; }

extern "C" bool fn_021b7b10(void*, void*, void*) { return true; }

extern "C" void* fn_021b7b18(const void*) { return 0; }

extern "C" bool fn_021b7b20(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021b7b34(void*) {}

extern "C" void* fn_021b7b38(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b7b44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048849c, data_104884a0, data_100413c8, Token,
                            data_10485ed4, data_10486d3c, data_100413b8, Token, data_10485ed0,
                            data_10486d38, data_100413a8);

extern "C" bool fn_021b7b4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
