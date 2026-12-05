#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003cf80[];

extern "C" void* fn_0219f670(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1003cf80>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219f6d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0219f728(void*, void*) { return true; }

extern "C" void fn_0219f788(void*) {}

extern "C" unsigned data_104a76c0;

extern "C" float data_104a76c4;

extern "C" float data_104a76c8;

extern "C" unsigned data_104a76cc;

extern "C" const float data_1003cf78;

extern "C" const float data_1003cf7c;

extern "C" void fn_0219f790() {
    sentinel_record::initialize<&data_104a76c0, &data_104a76c4, &data_104a76c8, &data_104a76cc,
                                &data_1003cf78, &data_1003cf7c>();
}

extern "C" bool fn_0219f7d0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0219f7dc(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0219f7e8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0219f7f4(void*) { return false; }

extern "C" bool fn_0219f7fc(void*) { return false; }

extern "C" bool fn_0219f804(void* p) { return true; }

extern "C" bool fn_0219f80c(void* p) { return false; }

extern "C" bool fn_0219f814(void* p) { return false; }

extern "C" bool fn_0219f81c(void*) { return true; }

extern "C" void fn_0219f824(void*) {}

extern "C" void* fn_0219f828(void*, void*) { return 0; }

extern "C" int fn_0219f830(const void*) { return 0; }

extern "C" bool fn_0219f838(void*, void*, void*) { return true; }

extern "C" void* fn_0219f840(const void*) { return 0; }

extern "C" bool fn_0219f848(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0219f85c(void*) {}

extern "C" void* fn_0219f860(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219f868(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488314, data_10488318, data_1003cf68, Token,
                            data_10485ed4, data_10486d3c, data_1003cf58, Token, data_10485ed0,
                            data_10486d38, data_1003cf48);

extern "C" bool fn_0219f870(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
