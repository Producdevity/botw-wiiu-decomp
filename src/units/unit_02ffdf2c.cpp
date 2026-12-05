#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1024cec8[];

extern "C" const unsigned char data_1024ced8[];

extern "C" const unsigned char data_1024cef0[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02ffdc54(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_1024cec8, data_1024ced8, data_1024cef0>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_105445ac;

extern "C" int fn_02ffde54() { return singleton_slot_call::refresh_and_read<&data_105445ac, 7>(); }

extern "C" unsigned int fn_02ffe514(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02ffe51c(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02ffe56c(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1024c9b8;

extern "C" float fn_02ffe58c(void* p) { return data_1024c9b8; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492148, data_1049214c, data_1024c8d4, Pointer,
                            data_10486708, data_10486fec, data_1024c8c4, Pointer, data_10486700,
                            data_10486f80, data_1024c8b4, Token, data_104866fc, data_10486f7c,
                            data_1024c8a4, Token, data_104866f8, data_10486f78, data_1024c864);

extern "C" bool fn_02ffecac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
