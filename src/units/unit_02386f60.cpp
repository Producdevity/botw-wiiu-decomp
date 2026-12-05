#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009562c[];

extern "C" void* fn_02386e5c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009562c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02386ec0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02386f54(void*, void*) { return true; }

extern "C" unsigned data_104bd7d0;

extern "C" float data_104bd7d4;

extern "C" float data_104bd7d8;

extern "C" unsigned data_104bd7dc;

extern "C" const float data_10095624;

extern "C" const float data_10095628;

extern "C" void fn_02386f60() {
    sentinel_record::initialize<&data_104bd7d0, &data_104bd7d4, &data_104bd7d8, &data_104bd7dc,
                                &data_10095624, &data_10095628>();
}

extern "C" bool fn_02386fa0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02386fac(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02386fb8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02386fc4(void*) { return false; }

extern "C" bool fn_02386fcc(void*) { return false; }

extern "C" void fn_02386fd8(void*) {}

extern "C" bool fn_02386fdc(void* p) { return false; }

extern "C" bool fn_02386fe4(void* p) { return false; }

extern "C" bool fn_02386fec(void*) { return true; }

extern "C" void fn_02386ff4(void*) {}

extern "C" void* fn_02386ff8(void*, void*) { return 0; }

extern "C" int fn_02387000(const void*) { return 0; }

extern "C" bool fn_02387008(void*, void*, void*) { return true; }

extern "C" void* fn_02387010(const void*) { return 0; }

extern "C" bool fn_02387018(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0238702c(void*) {}

extern "C" void* fn_02387030(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238703c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a300, data_1048a304, data_10095614, Token,
                            data_10485ed4, data_10486d3c, data_10095604, Token, data_10485ed0,
                            data_10486d38, data_100955f4);

extern "C" bool fn_02387044(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
