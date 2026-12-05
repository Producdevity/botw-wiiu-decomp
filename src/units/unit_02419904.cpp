#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100aed3c[];

extern "C" void* fn_0241982c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_100aed3c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02419890(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024198e4(void*, void*) { return true; }

extern "C" void fn_024198fc(void*) {}

extern "C" unsigned data_104c5ea8;

extern "C" float data_104c5eac;

extern "C" float data_104c5eb0;

extern "C" unsigned data_104c5eb4;

extern "C" const float data_100aed34;

extern "C" const float data_100aed38;

extern "C" void fn_02419904() {
    sentinel_record::initialize<&data_104c5ea8, &data_104c5eac, &data_104c5eb0, &data_104c5eb4,
                                &data_100aed34, &data_100aed38>();
}

extern "C" bool fn_02419944(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02419950(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0241995c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02419968(void*) { return false; }

extern "C" bool fn_02419970(void*) { return false; }

extern "C" bool fn_02419978(void* p) { return true; }

extern "C" bool fn_02419980(void* p) { return false; }

extern "C" bool fn_02419988(void* p) { return false; }

extern "C" bool fn_02419990(void*) { return true; }

extern "C" void fn_02419998(void*) {}

extern "C" void* fn_0241999c(void*, void*) { return 0; }

extern "C" int fn_024199a4(const void*) { return 0; }

extern "C" bool fn_024199ac(void*, void*, void*) { return true; }

extern "C" void* fn_024199b4(const void*) { return 0; }

extern "C" bool fn_024199bc(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_024199d0(void*) {}

extern "C" void* fn_024199d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024199dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab3c, data_1048ab40, data_100aed24, Token,
                            data_10485ed4, data_10486d3c, data_100aed14, Token, data_10485ed0,
                            data_10486d38, data_100aed04);

extern "C" bool fn_024199e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
