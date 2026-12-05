#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10245ec8[];

extern "C" const unsigned char data_10245ed8[];

extern "C" const unsigned char data_10245ef0[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fd2e44(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10245ec8, data_10245ed8, data_10245ef0>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_10542cb4;

extern "C" int fn_02fd2ff0() { return singleton_slot_call::refresh_and_read<&data_10542cb4, 7>(); }

extern "C" unsigned int fn_02fd3ba4(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fd3bac(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fd3bfc(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1024597c;

extern "C" float fn_02fd3c1c(void* p) { return data_1024597c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049201c, data_10492018, data_102458b4, Pointer,
                            data_10486708, data_10486fec, data_102458a4, Pointer, data_10486700,
                            data_10486f80, data_10245894, Token, data_104866fc, data_10486f7c,
                            data_10245884, Token, data_104866f8, data_10486f78, data_102457dc);

extern "C" bool fn_02fd433c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
