#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009591c[];

extern "C" void* fn_02387fc4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_1009591c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02388028(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0238809c(void*, void*) { return true; }

extern "C" unsigned data_104bd940;

extern "C" float data_104bd944;

extern "C" float data_104bd948;

extern "C" unsigned data_104bd94c;

extern "C" const float data_10095914;

extern "C" const float data_10095918;

extern "C" void fn_023880a8() {
    sentinel_record::initialize<&data_104bd940, &data_104bd944, &data_104bd948, &data_104bd94c,
                                &data_10095914, &data_10095918>();
}

extern "C" bool fn_023880e8(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023880f4(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02388100(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0238810c(void*) { return false; }

extern "C" bool fn_02388114(void*) { return false; }

extern "C" void fn_02388120(void*) {}

extern "C" bool fn_02388124(void* p) { return false; }

extern "C" bool fn_0238812c(void* p) { return false; }

extern "C" bool fn_02388134(void*) { return true; }

extern "C" void fn_0238813c(void*) {}

extern "C" void* fn_02388140(void*, void*) { return 0; }

extern "C" int fn_02388148(const void*) { return 0; }

extern "C" bool fn_02388150(void*, void*, void*) { return true; }

extern "C" void* fn_02388158(const void*) { return 0; }

extern "C" bool fn_02388160(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02388174(void*) {}

extern "C" void* fn_02388178(const void*, unsigned int) { return 0; }

extern "C" bool fn_02388184(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a318, data_1048a31c, data_10095904, Token,
                            data_10485ed4, data_10486d3c, data_100958f4, Token, data_10485ed0,
                            data_10486d38, data_100958e4);

extern "C" bool fn_0238818c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
