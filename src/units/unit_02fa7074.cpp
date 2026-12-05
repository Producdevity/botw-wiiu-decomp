#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1023e780[];

extern "C" const unsigned char data_1023e790[];

extern "C" const unsigned char data_1023e7a8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fa6c7c(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_1023e780, data_1023e790, data_1023e7a8>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_10541590;

extern "C" int fn_02fa6e40() { return singleton_slot_call::refresh_and_read<&data_10541590, 7>(); }

extern "C" unsigned int fn_02fa7604(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fa760c(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fa765c(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1023e290;

extern "C" float fn_02fa767c(void* p) { return data_1023e290; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920c8, data_104920cc, data_1023e19c, Pointer,
                            data_10486708, data_10486fec, data_1023e18c, Pointer, data_10486700,
                            data_10486f80, data_1023e17c, Token, data_104866fc, data_10486f7c,
                            data_1023e16c, Token, data_104866f8, data_10486f78, data_1023e12c);

extern "C" bool fn_02fa7d9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
