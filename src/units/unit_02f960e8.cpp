#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10239658[];

extern "C" const unsigned char data_10239668[];

extern "C" const unsigned char data_10239680[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f95fac(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10239658, data_10239668, data_10239680>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_1054052c;

extern "C" int fn_02f960a4() { return singleton_slot_call::refresh_and_read<&data_1054052c, 7>(); }

extern "C" unsigned int fn_02f96684(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02f9668c(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02f966dc(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1023916c;

extern "C" float fn_02f966fc(void* p) { return data_1023916c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049208c, data_10492090, data_1023909c, Pointer,
                            data_10486708, data_10486fec, data_1023908c, Pointer, data_10486700,
                            data_10486f80, data_1023907c, Token, data_104866fc, data_10486f7c,
                            data_1023906c, Token, data_104866f8, data_10486f78, data_1023902c);

extern "C" bool fn_02f96e1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
