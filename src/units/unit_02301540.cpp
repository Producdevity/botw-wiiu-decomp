#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02301404(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007e5e8[];

extern "C" void* fn_02301458(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007e5e8;
    return storage;
}

extern "C" unsigned data_104b6268;

extern "C" float data_104b626c;

extern "C" float data_104b6270;

extern "C" unsigned data_104b6274;

extern "C" const float data_1007e5e0;

extern "C" const float data_1007e5e4;

extern "C" void fn_02301540() {
    data_104b6268 = 0;
    data_104b626c = data_1007e5e0;
    data_104b6270 = data_1007e5e4;
    data_104b6274 = 0x8004efu;
}

extern "C" bool fn_02301580(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230158c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02301598(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023015a4(void*) { return false; }

extern "C" bool fn_023015ac(void*) { return false; }

extern "C" bool fn_023015b4(void*, void*) { return true; }

extern "C" void fn_023015c0(void*) {}

extern "C" bool fn_023015c8(void* p) { return false; }

extern "C" bool fn_023015d0(void* p) { return false; }

extern "C" bool fn_023015d8(void*) { return true; }

extern "C" void fn_023015e0(void*) {}

extern "C" void* fn_023015e4(void*, void*) { return 0; }

extern "C" int fn_023015ec(const void*) { return 0; }

extern "C" bool fn_023015f4(void*, void*, void*) { return true; }

extern "C" void* fn_023015fc(const void*) { return 0; }

extern "C" bool fn_02301604(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02301618(void*) {}

extern "C" void* fn_0230161c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02301628(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b60, data_10489b64, data_1007e5d0, Token,
                            data_10485ed4, data_10486d3c, data_1007e5c0, Token, data_10485ed0,
                            data_10486d38, data_1007e5b0);

extern "C" bool fn_02301630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
