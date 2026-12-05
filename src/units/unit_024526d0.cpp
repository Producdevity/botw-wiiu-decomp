#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0215c38c(void* object, unsigned flags);

extern "C" void fn_02452148(void* object, unsigned flags) {
    teardown::destroy<fn_0215c38c, 0, 0>(object, flags);
}

extern "C" unsigned data_104c83ec;

extern "C" float data_104c83f0;

extern "C" float data_104c83f4;

extern "C" unsigned data_104c83f8;

extern "C" const float data_100b9654;

extern "C" const float data_100b9658;

extern "C" void fn_024526d0() {
    data_104c83ec = 0;
    data_104c83f0 = data_100b9654;
    data_104c83f4 = data_100b9658;
    data_104c83f8 = 0x8004efu;
}

extern "C" bool fn_02452710(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02452754(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02452760(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245276c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02452778(void* p) { return false; }

extern "C" bool fn_02452780(void* p) { return false; }

extern "C" bool fn_02452788(void* p) { return true; }

extern "C" bool fn_02452790(void* p) { return false; }

extern "C" bool fn_02452798(void* p) { return false; }

extern "C" bool fn_024527a0(void* p) { return true; }

extern "C" void* fn_024527ac(void*, void*) { return 0; }

extern "C" int fn_024527b4(const void*) { return 0; }

extern "C" bool fn_024527bc(void* p) { return true; }

extern "C" void* fn_024527c4(const void*) { return 0; }

extern "C" bool fn_024527cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024527e0(void*) {}

extern "C" void* fn_024527e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245297c(void*, const void*) { return true; }

extern "C" bool fn_02452984(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aec4, data_1048aec8, data_100b9600, Pointer,
                            data_10487e98, data_10487e9c, data_100b95f0, Pointer, data_10485ed4,
                            data_10486d3c, data_100b95e0, Pointer, data_10485ed0, data_10486d38,
                            data_100b95d0);

extern "C" bool fn_0245298c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
