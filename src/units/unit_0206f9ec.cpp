#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000b9e0[];

extern "C" void* fn_0206f690(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000b9e0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0206f6fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0206f750(void*, void*) { return true; }

extern "C" unsigned data_1049afe8;

extern "C" float data_1049afec;

extern "C" float data_1049aff0;

extern "C" unsigned data_1049aff4;

extern "C" const float data_1000b9d8;

extern "C" const float data_1000b9dc;

extern "C" void fn_0206f9ec() {
    data_1049afe8 = 0;
    data_1049afec = data_1000b9d8;
    data_1049aff0 = data_1000b9dc;
    data_1049aff4 = 0x8004efu;
}

extern "C" bool fn_0206fa2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0206fa70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206fa7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206fa88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206fa94(void*) { return false; }

extern "C" bool fn_0206fa9c(void*) { return false; }

extern "C" bool fn_0206faa4(void*) { return true; }

extern "C" bool fn_0206faac(void*) { return false; }

extern "C" bool fn_0206fab4(void*) { return false; }

extern "C" bool fn_0206fabc(void*) { return true; }

extern "C" void fn_0206fac4(void*) {}

extern "C" void* fn_0206fac8(void*, void*) { return 0; }

extern "C" int fn_0206fad0(const void*) { return 0; }

extern "C" bool fn_0206fad8(void*, void*, void*) { return true; }

extern "C" void* fn_0206fae0(const void*) { return 0; }

extern "C" bool fn_0206fae8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206fafc(void*) {}

extern "C" void* fn_0206fb00(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206fc98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e0c, data_10486e10, data_1000b9b0, Token,
                            data_10485ed4, data_10486d3c, data_1000b9a0, Token, data_10485ed0,
                            data_10486d38, data_1000b990);

extern "C" bool fn_0206fca0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
