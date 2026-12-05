#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100821e4[];

extern "C" void* fn_0230efe0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100821e4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230f04c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230f334(void*, void*) { return true; }

extern "C" unsigned data_104b6ab8;

extern "C" float data_104b6abc;

extern "C" float data_104b6ac0;

extern "C" unsigned data_104b6ac4;

extern "C" const float data_100821dc;

extern "C" const float data_100821e0;

extern "C" void fn_0230f4a4() {
    data_104b6ab8 = 0;
    data_104b6abc = data_100821dc;
    data_104b6ac0 = data_100821e0;
    data_104b6ac4 = 0x8004efu;
}

extern "C" bool fn_0230f4e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0230f528(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230f534(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230f540(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230f54c(void*) { return false; }

extern "C" bool fn_0230f554(void*) { return false; }

extern "C" void fn_0230f560(void*) {}

extern "C" bool fn_0230f564(void* p) { return false; }

extern "C" bool fn_0230f56c(void* p) { return false; }

extern "C" bool fn_0230f574(void*) { return true; }

extern "C" void fn_0230f57c(void*) {}

extern "C" void* fn_0230f580(void*, void*) { return 0; }

extern "C" int fn_0230f588(const void*) { return 0; }

extern "C" bool fn_0230f590(void*, void*, void*) { return true; }

extern "C" void* fn_0230f598(const void*) { return 0; }

extern "C" bool fn_0230f5a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230f5b4(void*) {}

extern "C" void* fn_0230f5b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230f754(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ca8, data_10489cac, data_1008218c, Token,
                            data_10485ed4, data_10486d3c, data_1008217c, Token, data_10485ed0,
                            data_10486d38, data_1008216c);

extern "C" bool fn_0230f75c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
