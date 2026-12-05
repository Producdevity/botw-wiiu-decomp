#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102d2018[];

extern "C" void* fn_035035b8(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_102d2018>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0350361c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_03503744(void*, void*) { return true; }

extern "C" unsigned data_10555958;

extern "C" float data_1055595c;

extern "C" float data_10555960;

extern "C" unsigned data_10555964;

extern "C" const float data_102d2010;

extern "C" const float data_102d2014;

extern "C" void fn_03503750() {
    sentinel_record::initialize<&data_10555958, &data_1055595c, &data_10555960, &data_10555964,
                                &data_102d2010, &data_102d2014>();
}

extern "C" bool fn_03503790(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0350379c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_035037a8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_035037b4(void*) { return false; }

extern "C" bool fn_035037bc(void*) { return false; }

extern "C" void fn_035037c8(void*) {}

extern "C" bool fn_035037cc(void* p) { return false; }

extern "C" bool fn_035037d4(void* p) { return false; }

extern "C" bool fn_035037dc(void*) { return true; }

extern "C" void fn_035037e4(void*) {}

extern "C" void* fn_035037e8(void*, void*) { return 0; }

extern "C" int fn_035037f0(const void*) { return 0; }

extern "C" bool fn_035037f8(void*, void*, void*) { return true; }

extern "C" void* fn_03503800(const void*) { return 0; }

extern "C" bool fn_03503808(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0350381c(void*) {}

extern "C" void* fn_03503820(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350382c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe08, data_10494050, data_102d1fe0, Token,
                            data_10485ed4, data_10486d3c, data_102d1fd0, Token, data_10485ed0,
                            data_10486d38, data_102d1fc0);

extern "C" bool fn_03503834(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
