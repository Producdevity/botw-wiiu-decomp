#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10033250[];

extern "C" void* fn_02164eb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10033250;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02164f1c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02164f70(void*, void*) { return true; }

extern "C" void fn_02164ffc(void*) {}

extern "C" bool fn_02165218(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02165224(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02165230(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216523c(void*) { return false; }

extern "C" bool fn_02165244(void*) { return false; }

extern "C" bool fn_0216524c(void* p) { return true; }

extern "C" bool fn_02165254(void* p) { return false; }

extern "C" bool fn_0216525c(void* p) { return false; }

extern "C" bool fn_02165264(void*) { return true; }

extern "C" void fn_0216526c(void*) {}

extern "C" void* fn_02165270(void*, void*) { return 0; }

extern "C" int fn_02165278(const void*) { return 0; }

extern "C" bool fn_02165280(void*, void*, void*) { return true; }

extern "C" void* fn_02165288(const void*) { return 0; }

extern "C" bool fn_02165290(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021652a4(void*) {}

extern "C" void* fn_021652a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021652b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f5c, data_10487f60, data_1003322c, Token,
                            data_10485ed4, data_10486d3c, data_1003321c, Token, data_10485ed0,
                            data_10486d38, data_1003320c);

extern "C" bool fn_021652b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
