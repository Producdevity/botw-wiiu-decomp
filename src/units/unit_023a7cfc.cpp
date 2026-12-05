#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009bdd4[];

extern "C" void* fn_023a7b34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009bdd4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a7ba0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a7cb4(void*, void*) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1009bdac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023a7cbc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009bdac;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

extern "C" bool fn_023a7f10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a7f1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a7f28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a7f34(void*) { return false; }

extern "C" bool fn_023a7f3c(void*) { return false; }

extern "C" void fn_023a7f48(void*) {}

extern "C" bool fn_023a7f4c(void* p) { return false; }

extern "C" bool fn_023a7f54(void* p) { return false; }

extern "C" bool fn_023a7f5c(void*) { return true; }

extern "C" void fn_023a7f64(void*) {}

extern "C" void* fn_023a7f68(void*, void*) { return 0; }

extern "C" int fn_023a7f70(const void*) { return 0; }

extern "C" bool fn_023a7f78(void*, void*, void*) { return true; }

extern "C" void* fn_023a7f80(const void*) { return 0; }

extern "C" bool fn_023a7f88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a7f9c(void*) {}

extern "C" void* fn_023a7fa0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a7fac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a52c, data_1048a530, data_1009bd9c, Token,
                            data_10485ed4, data_10486d3c, data_1009bd8c, Token, data_10485ed0,
                            data_10486d38, data_1009bd7c);

extern "C" bool fn_023a7fb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
