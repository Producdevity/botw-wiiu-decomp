#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1006205c[];

extern "C" void* fn_022521fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1006205c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0225226c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022522c0(void*, void*) { return true; }

extern "C" bool fn_02252514(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02252520(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225252c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02252538(void*) { return false; }

extern "C" bool fn_02252540(void*) { return false; }

extern "C" bool fn_02252548(void* p) { return true; }

extern "C" bool fn_02252550(void* p) { return false; }

extern "C" bool fn_02252558(void* p) { return false; }

extern "C" bool fn_02252560(void*) { return true; }

extern "C" void fn_02252568(void*) {}

extern "C" void* fn_0225256c(void*, void*) { return 0; }

extern "C" int fn_02252574(const void*) { return 0; }

extern "C" bool fn_0225257c(void*, void*, void*) { return true; }

extern "C" void* fn_02252584(const void*) { return 0; }

extern "C" bool fn_0225258c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022525a0(void*) {}

extern "C" void* fn_022525a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022525ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489034, data_10489038, data_10062008, Token,
                            data_10485ed4, data_10486d3c, data_10061ff8, Token, data_10485ed0,
                            data_10486d38, data_10061fe8);

extern "C" bool fn_022525b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
