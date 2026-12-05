#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10041a54[];

extern "C" void* fn_021b97d4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10041a54>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b9838(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b988c(void*, void*) { return true; }

extern "C" void fn_021b9904(void*) {}

extern "C" unsigned data_104a9604;

extern "C" float data_104a9608;

extern "C" float data_104a960c;

extern "C" unsigned data_104a9610;

extern "C" const float data_10041a4c;

extern "C" const float data_10041a50;

extern "C" void fn_021b990c() {
    sentinel_record::initialize<&data_104a9604, &data_104a9608, &data_104a960c, &data_104a9610,
                                &data_10041a4c, &data_10041a50>();
}

extern "C" bool fn_021b994c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021b9958(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021b9964(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021b9970(void*) { return false; }

extern "C" bool fn_021b9978(void*) { return false; }

extern "C" bool fn_021b9980(void* p) { return true; }

extern "C" bool fn_021b9988(void* p) { return false; }

extern "C" bool fn_021b9990(void* p) { return false; }

extern "C" bool fn_021b9998(void*) { return true; }

extern "C" void fn_021b99a0(void*) {}

extern "C" void* fn_021b99a4(void*, void*) { return 0; }

extern "C" int fn_021b99ac(const void*) { return 0; }

extern "C" bool fn_021b99b4(void*, void*, void*) { return true; }

extern "C" void* fn_021b99bc(const void*) { return 0; }

extern "C" bool fn_021b99c4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021b99d8(void*) {}

extern "C" void* fn_021b99dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b99e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884c4, data_104884c8, data_10041a3c, Token,
                            data_10485ed4, data_10486d3c, data_10041a2c, Token, data_10485ed0,
                            data_10486d38, data_10041a1c);

extern "C" bool fn_021b99ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
