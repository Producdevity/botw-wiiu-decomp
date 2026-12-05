#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008206c[];

extern "C" void* fn_0230eb48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008206c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230ebac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230ee74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230ee80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230ee8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230ee98(void*) { return false; }

extern "C" bool fn_0230eea0(void*) { return false; }

extern "C" bool fn_0230eea8(void*, void*) { return true; }

extern "C" void fn_0230eeb4(void*) {}

extern "C" bool fn_0230eebc(void* p) { return false; }

extern "C" bool fn_0230eec4(void* p) { return false; }

extern "C" bool fn_0230eecc(void*) { return true; }

extern "C" void fn_0230eed4(void*) {}

extern "C" void* fn_0230eed8(void*, void*) { return 0; }

extern "C" int fn_0230eee0(const void*) { return 0; }

extern "C" bool fn_0230eee8(void*, void*, void*) { return true; }

extern "C" void* fn_0230eef0(const void*) { return 0; }

extern "C" bool fn_0230eef8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230ef0c(void*) {}

extern "C" void* fn_0230ef10(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230ef1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ca0, data_10489ca4, data_10082034, Token,
                            data_10485ed4, data_10486d3c, data_10082024, Token, data_10485ed0,
                            data_10486d38, data_10082014);

extern "C" bool fn_0230ef24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
