#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0235a414(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02357934(void*, const void*);

extern "C" unsigned char data_1008defc[];

extern "C" void* fn_0235a420(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02357934(storage, a);
    *(const void**)((char*)storage + 12) = data_1008defc;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" bool fn_0235ab84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0235abc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235abd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235abe0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235abec(void*) { return false; }

extern "C" bool fn_0235abf4(void*) { return false; }

extern "C" bool fn_0235abfc(void* p) { return true; }

extern "C" bool fn_0235ac04(void* p) { return false; }

extern "C" bool fn_0235ac0c(void* p) { return false; }

extern "C" bool fn_0235ac14(void*) { return true; }

extern "C" void fn_0235ac1c(void*) {}

extern "C" void* fn_0235ac20(void*, void*) { return 0; }

extern "C" int fn_0235ac28(const void*) { return 0; }

extern "C" bool fn_0235ac30(void*, void*, void*) { return true; }

extern "C" void* fn_0235ac38(const void*) { return 0; }

extern "C" bool fn_0235ac40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235ac54(void*) {}

extern "C" void* fn_0235ac58(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235adf0(void*, const void*) { return true; }

extern "C" bool fn_0235adf8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a08c, data_1048a090, data_1008dea0, Pointer,
                            data_10487fcc, data_10487fd0, data_1008de90, Pointer, data_10485ed4,
                            data_10486d3c, data_1008de80, Pointer, data_10485ed0, data_10486d38,
                            data_1008de70);

extern "C" bool fn_0235ae00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
