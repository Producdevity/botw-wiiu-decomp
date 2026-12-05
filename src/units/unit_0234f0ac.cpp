#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008c698[];

extern "C" void* fn_0234ed44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008c698;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234edb4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0234ee38(void*, void*) { return true; }

extern "C" bool fn_0234f2c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0234f304(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0234f348(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234f354(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234f360(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234f36c(void*) { return false; }

extern "C" bool fn_0234f374(void*) { return false; }

extern "C" void fn_0234f380(void*) {}

extern "C" bool fn_0234f384(void* p) { return false; }

extern "C" bool fn_0234f38c(void* p) { return false; }

extern "C" bool fn_0234f394(void*) { return true; }

extern "C" void fn_0234f39c(void*) {}

extern "C" void* fn_0234f3a0(void*, void*) { return 0; }

extern "C" int fn_0234f3a8(const void*) { return 0; }

extern "C" bool fn_0234f3b0(void*, void*, void*) { return true; }

extern "C" void* fn_0234f3b8(const void*) { return 0; }

extern "C" bool fn_0234f3c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234f3d4(void*) {}

extern "C" void* fn_0234f3d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234f704(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a014, data_1048a018, data_1008c65c, Token,
                            data_10485ed4, data_10486d3c, data_1008c64c, Token, data_10485ed0,
                            data_10486d38, data_1008c63c);

extern "C" bool fn_0234f70c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
