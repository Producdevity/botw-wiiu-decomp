#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c8544(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032c8598(void* p) { return true; }

extern "C" unsigned char data_102a7d70[];

extern "C" unsigned char data_102a7d68[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_032c8858(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a7d70;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a7d68;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_1054d29c;

extern "C" float data_1054d2a0;

extern "C" float data_1054d2a4;

extern "C" unsigned data_1054d2a8;

extern "C" const float data_102a7d7c;

extern "C" const float data_102a7d80;

extern "C" void fn_032c88cc() {
    data_1054d29c = 0;
    data_1054d2a0 = data_102a7d7c;
    data_1054d2a4 = data_102a7d80;
    data_1054d2a8 = 0x8004efu;
}

extern "C" bool fn_032c890c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c8918(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c8924(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c8930(void* p) { return false; }

extern "C" bool fn_032c8938(void* p) { return false; }

extern "C" bool fn_032c8940(void* p) { return true; }

extern "C" bool fn_032c8948(void* p) { return false; }

extern "C" bool fn_032c8950(void* p) { return false; }

extern "C" bool fn_032c8958(void* p) { return true; }

extern "C" void* fn_032c8964(void*, void*) { return 0; }

extern "C" int fn_032c896c(const void*) { return 0; }

extern "C" bool fn_032c8974(void* p) { return true; }

extern "C" void* fn_032c897c(const void*) { return 0; }

extern "C" bool fn_032c8984(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c8998(void*) {}

extern "C" void* fn_032c899c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c89a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdcc, data_10492cdc, data_102a7d48, Token,
                            data_10485ed4, data_10486d3c, data_102a7d38, Token, data_10485ed0,
                            data_10486d38, data_102a7d28);

extern "C" bool fn_032c89ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
