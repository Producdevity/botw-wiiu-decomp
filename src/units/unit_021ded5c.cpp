#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10049d70[];

extern "C" void* fn_021dec78(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10049d70>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021decdc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ded50(void*, void*) { return true; }

extern "C" unsigned data_104aa7e8;

extern "C" float data_104aa7ec;

extern "C" float data_104aa7f0;

extern "C" unsigned data_104aa7f4;

extern "C" const float data_10049d68;

extern "C" const float data_10049d6c;

extern "C" void fn_021ded5c() {
    sentinel_record::initialize<&data_104aa7e8, &data_104aa7ec, &data_104aa7f0, &data_104aa7f4,
                                &data_10049d68, &data_10049d6c>();
}

extern "C" bool fn_021ded9c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021deda8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021dedb4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021dedc0(void*) { return false; }

extern "C" bool fn_021dedc8(void*) { return false; }

extern "C" void fn_021dedd4(void*) {}

extern "C" bool fn_021dedd8(void* p) { return false; }

extern "C" bool fn_021dede0(void* p) { return false; }

extern "C" bool fn_021dede8(void*) { return true; }

extern "C" void fn_021dedf0(void*) {}

extern "C" void* fn_021dedf4(void*, void*) { return 0; }

extern "C" int fn_021dedfc(const void*) { return 0; }

extern "C" bool fn_021dee04(void*, void*, void*) { return true; }

extern "C" void* fn_021dee0c(const void*) { return 0; }

extern "C" bool fn_021dee14(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021dee28(void*) {}

extern "C" void* fn_021dee2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dee38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488764, data_10488768, data_10049d58, Token,
                            data_10485ed4, data_10486d3c, data_10049d48, Token, data_10485ed0,
                            data_10486d38, data_10049d38);

extern "C" bool fn_021dee40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
