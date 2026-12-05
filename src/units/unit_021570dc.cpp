#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10030014[];

extern "C" void* fn_02156e18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10030014;
    *(unsigned char*)((char*)storage + 16) = 1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02156e84(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02156ed8(void*, void*) { return true; }

extern "C" void fn_021570d4(void*) {}

extern "C" bool fn_02157304(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02157310(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215731c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02157328(void*) { return false; }

extern "C" bool fn_02157330(void*) { return false; }

extern "C" bool fn_02157338(void* p) { return true; }

extern "C" bool fn_02157340(void* p) { return false; }

extern "C" bool fn_02157348(void* p) { return false; }

extern "C" bool fn_02157350(void*) { return true; }

extern "C" void fn_02157358(void*) {}

extern "C" void* fn_0215735c(void*, void*) { return 0; }

extern "C" int fn_02157364(const void*) { return 0; }

extern "C" bool fn_0215736c(void*, void*, void*) { return true; }

extern "C" void* fn_02157374(const void*) { return 0; }

extern "C" bool fn_0215737c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02157390(void*) {}

extern "C" void* fn_02157394(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215739c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e20, data_10487e24, data_1002ffb8, Token,
                            data_10485ed4, data_10486d3c, data_1002ffa8, Token, data_10485ed0,
                            data_10486d38, data_1002ff98);

extern "C" bool fn_021573a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
