#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085e78[];

extern "C" void* fn_02321874(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10085e78;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023218d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_03075d40(void* context);

extern "C" int fn_0232192c(void* context) {
    fn_03075d40(context);
    return true;
}

extern "C" bool fn_02321b64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02321b70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02321b7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02321b88(void*) { return false; }

extern "C" bool fn_02321b90(void*) { return false; }

extern "C" bool fn_02321b98(void*, void*) { return true; }

extern "C" void fn_02321ba4(void*) {}

extern "C" bool fn_02321bac(void* p) { return false; }

extern "C" bool fn_02321bb4(void* p) { return false; }

extern "C" bool fn_02321bbc(void*) { return true; }

extern "C" void fn_02321bc4(void*) {}

extern "C" void* fn_02321bc8(void*, void*) { return 0; }

extern "C" int fn_02321bd0(const void*) { return 0; }

extern "C" bool fn_02321bd8(void*, void*, void*) { return true; }

extern "C" void* fn_02321be0(const void*) { return 0; }

extern "C" bool fn_02321be8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02321bfc(void*) {}

extern "C" void* fn_02321c00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02321c0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489e08, data_10489e0c, data_10085e54, Token,
                            data_10485ed4, data_10486d3c, data_10085e44, Token, data_10485ed0,
                            data_10486d38, data_10085e34);

extern "C" bool fn_02321c14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
