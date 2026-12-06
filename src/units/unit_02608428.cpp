#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02607bcc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02607c20(void* p) { return true; }

extern "C" unsigned data_104d63f4;

extern "C" float data_104d63f8;

extern "C" float data_104d63fc;

extern "C" unsigned data_104d6400;

extern "C" const float data_100f5928;

extern "C" const float data_100f592c;

extern "C" void fn_02608428() {
    data_104d63f4 = 0;
    data_104d63f8 = data_100f5928;
    data_104d63fc = data_100f592c;
    data_104d6400 = 0x8004efu;
}

extern "C" bool fn_02608468(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026085b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026085c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026085d0(void* p) { return false; }

extern "C" bool fn_026085d8(void* p) { return false; }

extern "C" bool fn_026085e0(void* p) { return true; }

extern "C" bool fn_026085e8(void* p) { return false; }

extern "C" bool fn_026085f0(void* p) { return false; }

extern "C" bool fn_026085f8(void* p) { return true; }

extern "C" int fn_026087a0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026087a8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026087c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026087d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf28, data_1048bf24, data_100f5874, Token,
                            data_10485ed8, data_10486e88, data_100f5864, Token, data_10485ed0,
                            data_10486d38, data_100f5854);

extern "C" bool fn_026087dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
