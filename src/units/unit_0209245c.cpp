#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10012228[];

extern "C" void* fn_02092380(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_10012228>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020923e4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02092438(void*, void*) { return true; }

extern "C" void fn_02092454(void*) {}

extern "C" unsigned data_1049cba4;

extern "C" float data_1049cba8;

extern "C" float data_1049cbac;

extern "C" unsigned data_1049cbb0;

extern "C" const float data_10012220;

extern "C" const float data_10012224;

extern "C" void fn_0209245c() {
    sentinel_record::initialize<&data_1049cba4, &data_1049cba8, &data_1049cbac, &data_1049cbb0,
                                &data_10012220, &data_10012224>();
}

extern "C" bool fn_0209249c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020924a8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020924b4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020924c0(void*) { return false; }

extern "C" bool fn_020924c8(void*) { return false; }

extern "C" bool fn_020924d0(void* p) { return true; }

extern "C" bool fn_020924d8(void* p) { return false; }

extern "C" bool fn_020924e0(void* p) { return false; }

extern "C" bool fn_020924e8(void*) { return true; }

extern "C" void fn_020924f0(void*) {}

extern "C" void* fn_020924f4(void*, void*) { return 0; }

extern "C" int fn_020924fc(const void*) { return 0; }

extern "C" bool fn_02092504(void*, void*, void*) { return true; }

extern "C" void* fn_0209250c(const void*) { return 0; }

extern "C" bool fn_02092514(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02092528(void*) {}

extern "C" void* fn_0209252c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02092534(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048719c, data_104871a0, data_10012210, Token,
                            data_10485ed4, data_10486d3c, data_10012200, Token, data_10485ed0,
                            data_10486d38, data_100121f0);

extern "C" bool fn_0209253c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
