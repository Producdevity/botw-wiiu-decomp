#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100120b8[];

extern "C" void* fn_02092074(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100120b8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020920e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02092134(void*, void*) { return true; }

extern "C" void fn_02092160(void*) {}

extern "C" unsigned char data_100120a4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02092164(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100120a4;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049cb84;

extern "C" float data_1049cb88;

extern "C" float data_1049cb8c;

extern "C" unsigned data_1049cb90;

extern "C" const float data_100120b0;

extern "C" const float data_100120b4;

extern "C" void fn_020921a4() {
    data_1049cb84 = 0;
    data_1049cb88 = data_100120b0;
    data_1049cb8c = data_100120b4;
    data_1049cb90 = 0x8004efu;
}

extern "C" bool fn_020921e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020921f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020921fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02092208(void*) { return false; }

extern "C" bool fn_02092210(void*) { return false; }

extern "C" bool fn_02092218(void* p) { return true; }

extern "C" bool fn_02092220(void* p) { return false; }

extern "C" bool fn_02092228(void* p) { return false; }

extern "C" bool fn_02092230(void*) { return true; }

extern "C" void fn_02092238(void*) {}

extern "C" void* fn_0209223c(void*, void*) { return 0; }

extern "C" int fn_02092244(const void*) { return 0; }

extern "C" bool fn_0209224c(void*, void*, void*) { return true; }

extern "C" void* fn_02092254(const void*) { return 0; }

extern "C" bool fn_0209225c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02092270(void*) {}

extern "C" void* fn_02092274(const void*, unsigned int) { return 0; }

extern "C" bool fn_0209227c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048718c, data_10487190, data_10012094, Token,
                            data_10485ed4, data_10486d3c, data_10012084, Token, data_10485ed0,
                            data_10486d38, data_10012074);

extern "C" bool fn_02092284(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
