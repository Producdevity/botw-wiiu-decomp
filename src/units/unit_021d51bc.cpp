#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10047058[];

extern "C" void* fn_021d5068(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10047058>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021d50cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021d5120(void*, void*) { return true; }

extern "C" void fn_021d51b4(void*) {}

extern "C" unsigned data_104aa0e4;

extern "C" float data_104aa0e8;

extern "C" float data_104aa0ec;

extern "C" unsigned data_104aa0f0;

extern "C" const float data_10047050;

extern "C" const float data_10047054;

extern "C" void fn_021d51bc() {
    sentinel_record::initialize<&data_104aa0e4, &data_104aa0e8, &data_104aa0ec, &data_104aa0f0,
                                &data_10047050, &data_10047054>();
}

extern "C" bool fn_021d51fc(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021d5208(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021d5214(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021d5220(void*) { return false; }

extern "C" bool fn_021d5228(void*) { return false; }

extern "C" bool fn_021d5230(void* p) { return true; }

extern "C" bool fn_021d5238(void* p) { return false; }

extern "C" bool fn_021d5240(void* p) { return false; }

extern "C" bool fn_021d5248(void*) { return true; }

extern "C" void fn_021d5250(void*) {}

extern "C" void* fn_021d5254(void*, void*) { return 0; }

extern "C" int fn_021d525c(const void*) { return 0; }

extern "C" bool fn_021d5264(void*, void*, void*) { return true; }

extern "C" void* fn_021d526c(const void*) { return 0; }

extern "C" bool fn_021d5274(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021d5288(void*) {}

extern "C" void* fn_021d528c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d5294(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488664, data_10488668, data_10047040, Token,
                            data_10485ed4, data_10486d3c, data_10047030, Token, data_10485ed0,
                            data_10486d38, data_10047020);

extern "C" bool fn_021d529c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
