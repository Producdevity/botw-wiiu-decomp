#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102503a0[];

extern "C" const unsigned char data_102503b0[];

extern "C" const unsigned char data_102503c8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_0300e1d8(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_102503a0, data_102503b0, data_102503c8>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_105453fc;

extern "C" int fn_0300e2d0() { return singleton_slot_call::refresh_and_read<&data_105453fc, 7>(); }

extern "C" unsigned int fn_0300e6e4(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_0300e6ec(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_0300e73c(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1024fec0;

extern "C" float fn_0300e75c(void* p) { return data_1024fec0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491940, data_10491944, data_1024fde4, Pointer,
                            data_10486708, data_10486fec, data_1024fdd4, Pointer, data_10486700,
                            data_10486f80, data_1024fdc4, Token, data_104866fc, data_10486f7c,
                            data_1024fdb4, Token, data_104866f8, data_10486f78, data_1024fd74);

extern "C" bool fn_0300ee7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
