#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009c068[];

extern "C" void* fn_023a8810(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009c068;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a8874(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a8920(void*, void*) { return true; }

extern "C" bool fn_023a8b54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a8b60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a8b6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a8b78(void*) { return false; }

extern "C" bool fn_023a8b80(void*) { return false; }

extern "C" void fn_023a8b8c(void*) {}

extern "C" bool fn_023a8b90(void* p) { return false; }

extern "C" bool fn_023a8b98(void* p) { return false; }

extern "C" bool fn_023a8ba0(void*) { return true; }

extern "C" void fn_023a8ba8(void*) {}

extern "C" void* fn_023a8bac(void*, void*) { return 0; }

extern "C" int fn_023a8bb4(const void*) { return 0; }

extern "C" bool fn_023a8bbc(void*, void*, void*) { return true; }

extern "C" void* fn_023a8bc4(const void*) { return 0; }

extern "C" bool fn_023a8bcc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a8be0(void*) {}

extern "C" void* fn_023a8be4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a8bf0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a53c, data_1048a540, data_1009c044, Token,
                            data_10485ed4, data_10486d3c, data_1009c034, Token, data_10485ed0,
                            data_10486d38, data_1009c024);

extern "C" bool fn_023a8bf8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
