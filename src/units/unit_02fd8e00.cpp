#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10247888[];

extern "C" const unsigned char data_10247898[];

extern "C" const unsigned char data_102478b0[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fd8c14(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10247888, data_10247898, data_102478b0>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_105433d8;

extern "C" int fn_02fd8dbc() { return singleton_slot_call::refresh_and_read<&data_105433d8, 7>(); }

extern "C" unsigned int fn_02fd91b4(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fd91bc(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fd920c(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_10247388;

extern "C" float fn_02fd922c(void* p) { return data_10247388; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488444, data_10488448, data_102472b4, Pointer,
                            data_10486708, data_10486fec, data_102472a4, Pointer, data_10486700,
                            data_10486f80, data_10247294, Token, data_104866fc, data_10486f7c,
                            data_10247284, Token, data_104866f8, data_10486f78, data_10247244);

extern "C" bool fn_02fd994c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
