#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100ab428[];

extern "C" void* fn_02404d74(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ab428;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02404dd8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02404e2c(void*, void*) { return true; }

extern "C" void fn_02405310(void*) {}

extern "C" unsigned data_104c4e98;

extern "C" float data_104c4e9c;

extern "C" float data_104c4ea0;

extern "C" unsigned data_104c4ea4;

extern "C" const float data_100ab420;

extern "C" const float data_100ab424;

extern "C" void fn_02405318() {
    data_104c4e98 = 0;
    data_104c4e9c = data_100ab420;
    data_104c4ea0 = data_100ab424;
    data_104c4ea4 = 0x8004efu;
}

extern "C" bool fn_02405358(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02405364(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02405370(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240537c(void*) { return false; }

extern "C" bool fn_02405384(void*) { return false; }

extern "C" bool fn_0240538c(void* p) { return true; }

extern "C" bool fn_02405394(void* p) { return false; }

extern "C" bool fn_0240539c(void* p) { return false; }

extern "C" bool fn_024053a4(void*) { return true; }

extern "C" void fn_024053ac(void*) {}

extern "C" void* fn_024053b0(void*, void*) { return 0; }

extern "C" int fn_024053b8(const void*) { return 0; }

extern "C" bool fn_024053c0(void*, void*, void*) { return true; }

extern "C" void* fn_024053c8(const void*) { return 0; }

extern "C" bool fn_024053d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024053e4(void*) {}

extern "C" void* fn_024053e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_024053f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aa10, data_1048aa14, data_100ab3f4, Token,
                            data_10485ed4, data_10486d3c, data_100ab3e4, Token, data_10485ed0,
                            data_10486d38, data_100ab3d4);

extern "C" bool fn_024053f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
