#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009cd9c[];

extern "C" void* fn_023abb94(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009cd9c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023abbf8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023abd14(void*, void*) { return true; }

extern "C" unsigned data_104bfebc;

extern "C" float data_104bfec0;

extern "C" float data_104bfec4;

extern "C" unsigned data_104bfec8;

extern "C" const float data_1009cd94;

extern "C" const float data_1009cd98;

extern "C" void fn_023abd20() {
    sentinel_record::initialize<&data_104bfebc, &data_104bfec0, &data_104bfec4, &data_104bfec8,
                                &data_1009cd94, &data_1009cd98>();
}

extern "C" bool fn_023abd60(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023abd6c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023abd78(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023abd84(void*) { return false; }

extern "C" bool fn_023abd8c(void*) { return false; }

extern "C" void fn_023abd98(void*) {}

extern "C" bool fn_023abd9c(void* p) { return false; }

extern "C" bool fn_023abda4(void* p) { return false; }

extern "C" bool fn_023abdac(void*) { return true; }

extern "C" void fn_023abdb4(void*) {}

extern "C" void* fn_023abdb8(void*, void*) { return 0; }

extern "C" int fn_023abdc0(const void*) { return 0; }

extern "C" bool fn_023abdc8(void*, void*, void*) { return true; }

extern "C" void* fn_023abdd0(const void*) { return 0; }

extern "C" bool fn_023abdd8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023abdec(void*) {}

extern "C" void* fn_023abdf0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023abdfc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a58c, data_1048a590, data_1009cd50, Token,
                            data_10485ed4, data_10486d3c, data_1009cd40, Token, data_10485ed0,
                            data_10486d38, data_1009cd30);

extern "C" bool fn_023abe04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
