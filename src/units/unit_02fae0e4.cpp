#include "botw/singleton_slot_call.h"
#include "botw/table_teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10240bfc[];

extern "C" const unsigned char data_10240c0c[];

extern "C" const unsigned char data_10240c24[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02facb98(void* object, unsigned flags) {
    table_teardown::destroy<fn_03008534, data_10240bfc, data_10240c0c, data_10240c24>(object,
                                                                                      flags);
}

extern "C" singleton_slot_call::Singleton data_10541a78;

extern "C" int fn_02fad074() { return singleton_slot_call::refresh_and_read<&data_10541a78, 7>(); }

extern "C" unsigned int fn_02fae870(const void* owner) {
    return bounded_record_lookup::key_count(owner);
}

extern "C" const unsigned char* fn_02fae878(const void* owner, unsigned int index) {
    return bounded_record_lookup::key_at(owner, index);
}

extern "C" const void* fn_02fae8c8(const void* owner, unsigned int index) {
    return bounded_record_lookup::value_at(owner, index);
}

extern "C" const float data_1024064c;

extern "C" float fn_02fae8e8(void* p) { return data_1024064c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920ec, data_104920f0, data_10240584, Pointer,
                            data_10486708, data_10486fec, data_10240574, Pointer, data_10486700,
                            data_10486f80, data_10240564, Token, data_104866fc, data_10486f7c,
                            data_10240554, Token, data_104866f8, data_10486f78, data_102404ac);

extern "C" bool fn_02faf008(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
