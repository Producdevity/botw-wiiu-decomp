#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10232a20[];

extern "C" const unsigned char data_10232a30[];

extern "C" const unsigned char data_10232a48[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f7b704(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10232a20, data_10232a30, data_10232a48>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_1053f254;

extern "C" int fn_02f7b874() { return singleton_slot_call::refresh_and_read<&data_1053f254, 7>(); }

extern "C" unsigned int fn_02f7c20c(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02f7c214(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02f7c264(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_102324a4;

extern "C" float fn_02f7c284(void* p) { return data_102324a4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491808, data_1049180c, data_102323dc, Pointer,
                            data_10486708, data_10486fec, data_102323cc, Pointer, data_10486700,
                            data_10486f80, data_102323bc, Token, data_104866fc, data_10486f7c,
                            data_102323ac, Token, data_104866f8, data_10486f78, data_1023236c);

extern "C" bool fn_02f7c9a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
