#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244c3c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244c5c4(void* p) { return true; }

extern "C" unsigned data_104c7e6c;

extern "C" float data_104c7e70;

extern "C" float data_104c7e74;

extern "C" unsigned data_104c7e78;

extern "C" const float data_100b8988;

extern "C" const float data_100b898c;

extern "C" void fn_0244ca58() {
    data_104c7e6c = 0;
    data_104c7e70 = data_100b8988;
    data_104c7e74 = data_100b898c;
    data_104c7e78 = 0x8004efu;
}

extern "C" bool fn_0244ca98(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0244cadc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244cae8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244caf4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244cb00(void* p) { return false; }

extern "C" bool fn_0244cb08(void* p) { return false; }

extern "C" bool fn_0244cb18(void* p) { return false; }

extern "C" bool fn_0244cb20(void* p) { return false; }

extern "C" bool fn_0244cb28(void* p) { return true; }

extern "C" void* fn_0244cb34(void*, void*) { return 0; }

extern "C" int fn_0244cb3c(const void*) { return 0; }

extern "C" bool fn_0244cb44(void* p) { return true; }

extern "C" void* fn_0244cb4c(const void*) { return 0; }

extern "C" bool fn_0244cb54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244cb68(void*) {}

extern "C" void* fn_0244cb6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244cd08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae84, data_1048ae88, data_100b8930, Token,
                            data_10485ed4, data_10486d3c, data_100b8920, Token, data_10485ed0,
                            data_10486d38, data_100b8910);

extern "C" bool fn_0244cd10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
