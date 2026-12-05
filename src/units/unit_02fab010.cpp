#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1023fda0[];

extern "C" const unsigned char data_1023fdb0[];

extern "C" const unsigned char data_1023fdc8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02faaed4(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_1023fda0, data_1023fdb0, data_1023fdc8>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_10541a50;

extern "C" int fn_02faafcc() { return singleton_slot_call::refresh_and_read<&data_10541a50, 7>(); }

extern "C" unsigned int fn_02fab3c8(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fab3d0(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fab420(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1023f8c0;

extern "C" float fn_02fab440(void* p) { return data_1023f8c0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920e0, data_104920e4, data_1023f7dc, Pointer,
                            data_10486708, data_10486fec, data_1023f7cc, Pointer, data_10486700,
                            data_10486f80, data_1023f7bc, Token, data_104866fc, data_10486f7c,
                            data_1023f7ac, Token, data_104866f8, data_10486f78, data_1023f76c);

extern "C" bool fn_02fabb60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
