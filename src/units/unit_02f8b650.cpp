#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10236558[];

extern "C" const unsigned char data_10236568[];

extern "C" const unsigned char data_10236580[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f8b07c(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10236558, data_10236568, data_10236580>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_1053fb88;

extern "C" int fn_02f8b60c() { return singleton_slot_call::refresh_and_read<&data_1053fb88, 7>(); }

extern "C" unsigned int fn_02f8bf80(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02f8bf88(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02f8bfd8(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_10235e2c;

extern "C" float fn_02f8bff8(void* p) { return data_10235e2c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488414, data_10488418, data_10235d14, Pointer,
                            data_10486708, data_10486fec, data_10235d04, Pointer, data_10486700,
                            data_10486f80, data_10235cf4, Token, data_104866fc, data_10486f7c,
                            data_10235ce4, Token, data_104866f8, data_10486f78, data_10235c3c);

extern "C" bool fn_02f8c718(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
