#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10242158[];

extern "C" const unsigned char data_10242168[];

extern "C" const unsigned char data_10242180[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fb88a8(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10242158, data_10242168, data_10242180>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_10541ee0;

extern "C" int fn_02fb8ab4() { return singleton_slot_call::refresh_and_read<&data_10541ee0, 7>(); }

extern "C" unsigned int fn_02fb933c(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fb9344(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fb9394(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_10241c10;

extern "C" float fn_02fb93b4(void* p) { return data_10241c10; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486fe4, data_10486fe8, data_10241b3c, Pointer,
                            data_10486708, data_10486fec, data_10241b2c, Pointer, data_10486700,
                            data_10486f80, data_10241b1c, Token, data_104866fc, data_10486f7c,
                            data_10241b0c, Token, data_104866f8, data_10486f78, data_10241acc);

extern "C" bool fn_02fb9ad4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
