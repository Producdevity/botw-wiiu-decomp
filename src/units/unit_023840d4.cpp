#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100949c4[];

extern "C" void* fn_02383f80(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_100949c4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02383fe4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023840c8(void*, void*) { return true; }

extern "C" unsigned data_104bd4e4;

extern "C" float data_104bd4e8;

extern "C" float data_104bd4ec;

extern "C" unsigned data_104bd4f0;

extern "C" const float data_100949bc;

extern "C" const float data_100949c0;

extern "C" void fn_023840d4() {
    sentinel_record::initialize<&data_104bd4e4, &data_104bd4e8, &data_104bd4ec, &data_104bd4f0,
                                &data_100949bc, &data_100949c0>();
}

extern "C" bool fn_02384114(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02384120(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0238412c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02384138(void*) { return false; }

extern "C" bool fn_02384140(void*) { return false; }

extern "C" void fn_0238414c(void*) {}

extern "C" bool fn_02384150(void* p) { return false; }

extern "C" bool fn_02384158(void* p) { return false; }

extern "C" bool fn_02384160(void*) { return true; }

extern "C" void fn_02384168(void*) {}

extern "C" void* fn_0238416c(void*, void*) { return 0; }

extern "C" int fn_02384174(const void*) { return 0; }

extern "C" bool fn_0238417c(void*, void*, void*) { return true; }

extern "C" void* fn_02384184(const void*) { return 0; }

extern "C" bool fn_0238418c(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023841a0(void*) {}

extern "C" void* fn_023841a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023841b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2d0, data_1048a2d4, data_100949ac, Token,
                            data_10485ed4, data_10486d3c, data_1009499c, Token, data_10485ed0,
                            data_10486d38, data_1009498c);

extern "C" bool fn_023841b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
