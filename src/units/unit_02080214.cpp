#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000ed18[];

extern "C" void* fn_0207fff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000ed18;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0208005c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02080208(void*, void*) { return true; }

extern "C" bool fn_02080460(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208046c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02080478(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02080484(void*) { return false; }

extern "C" bool fn_0208048c(void*) { return false; }

extern "C" void fn_02080498(void*) {}

extern "C" bool fn_0208049c(void* p) { return false; }

extern "C" bool fn_020804a4(void* p) { return false; }

extern "C" bool fn_020804ac(void*) { return true; }

extern "C" void fn_020804b4(void*) {}

extern "C" void* fn_020804b8(void*, void*) { return 0; }

extern "C" int fn_020804c0(const void*) { return 0; }

extern "C" bool fn_020804c8(void*, void*, void*) { return true; }

extern "C" void* fn_020804d0(const void*) { return 0; }

extern "C" bool fn_020804d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020804ec(void*) {}

extern "C" void* fn_020804f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020804fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487014, data_10487018, data_1000ecb4, Token,
                            data_10485ed4, data_10486d3c, data_1000eca4, Token, data_10485ed0,
                            data_10486d38, data_1000ec94);

extern "C" bool fn_02080504(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
