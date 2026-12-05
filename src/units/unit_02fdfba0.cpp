#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10248fe8[];

extern "C" const unsigned char data_10248ff8[];

extern "C" const unsigned char data_10249010[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fdf908(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10248fe8, data_10248ff8, data_10249010>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_105436dc;

extern "C" int fn_02fdfa00() { return singleton_slot_call::refresh_and_read<&data_105436dc, 7>(); }

extern "C" unsigned int fn_02fdff40(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fdff48(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fdff98(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_10248b0c;

extern "C" float fn_02fdffb8(void* p) { return data_10248b0c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049212c, data_10492130, data_10248a1c, Pointer,
                            data_10486708, data_10486fec, data_10248a0c, Pointer, data_10486700,
                            data_10486f80, data_102489fc, Token, data_104866fc, data_10486f7c,
                            data_102489ec, Token, data_104866f8, data_10486f78, data_102489ac);

extern "C" bool fn_02fe06d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
