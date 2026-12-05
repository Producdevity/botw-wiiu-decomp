#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102351b0[];

extern "C" const unsigned char data_102351c0[];

extern "C" const unsigned char data_102351d8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f869a4(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_102351b0, data_102351c0, data_102351d8>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_1053f9fc;

extern "C" int fn_02f86b70() { return singleton_slot_call::refresh_and_read<&data_1053f9fc, 7>(); }

extern "C" unsigned int fn_02f86ff4(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02f86ffc(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02f8704c(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_10234cd4;

extern "C" float fn_02f8706c(void* p) { return data_10234cd4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492040, data_10492044, data_10234bdc, Pointer,
                            data_10486708, data_10486fec, data_10234bcc, Pointer, data_10486700,
                            data_10486f80, data_10234bbc, Token, data_104866fc, data_10486f7c,
                            data_10234bac, Token, data_104866f8, data_10486f78, data_10234b6c);

extern "C" bool fn_02f8778c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
