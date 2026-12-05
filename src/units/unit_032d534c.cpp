#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d4944(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d4998(void* p) { return true; }

extern "C" unsigned data_1054d3f4;

extern "C" float data_1054d3f8;

extern "C" float data_1054d3fc;

extern "C" unsigned data_1054d400;

extern "C" const float data_102a9824;

extern "C" const float data_102a9828;

extern "C" void fn_032d534c() {
    data_1054d3f4 = 0;
    data_1054d3f8 = data_102a9824;
    data_1054d3fc = data_102a9828;
    data_1054d400 = 0x8004efu;
}

extern "C" bool fn_032d538c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032d53d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d53dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d53e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d53f4(void* p) { return false; }

extern "C" bool fn_032d53fc(void* p) { return false; }

extern "C" bool fn_032d5404(void* p) { return true; }

extern "C" bool fn_032d540c(void* p) { return false; }

extern "C" bool fn_032d5414(void* p) { return false; }

extern "C" bool fn_032d541c(void* p) { return true; }

extern "C" void* fn_032d5428(void*, void*) { return 0; }

extern "C" int fn_032d5430(const void*) { return 0; }

extern "C" bool fn_032d5438(void* p) { return true; }

extern "C" void* fn_032d5440(const void*) { return 0; }

extern "C" bool fn_032d5448(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d545c(void*) {}

extern "C" void* fn_032d5460(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d55f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdfc, data_10492d10, data_102a97c8, Token,
                            data_10485ed4, data_10486d3c, data_102a97b8, Token, data_10485ed0,
                            data_10486d38, data_102a97a8);

extern "C" bool fn_032d5600(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
