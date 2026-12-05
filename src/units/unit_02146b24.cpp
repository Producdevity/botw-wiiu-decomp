#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002cb54[];

extern "C" void* fn_021468f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002cb54;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02146960(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021469b4(void*, void*) { return true; }

extern "C" void fn_021469bc(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_02146b1c(void*) {}

extern "C" bool fn_02146d38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02146d44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02146d50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02146d5c(void*) { return false; }

extern "C" bool fn_02146d64(void*) { return false; }

extern "C" bool fn_02146d6c(void* p) { return true; }

extern "C" bool fn_02146d74(void* p) { return false; }

extern "C" bool fn_02146d7c(void* p) { return false; }

extern "C" bool fn_02146d84(void*) { return true; }

extern "C" void fn_02146d8c(void*) {}

extern "C" void* fn_02146d90(void*, void*) { return 0; }

extern "C" int fn_02146d98(const void*) { return 0; }

extern "C" bool fn_02146da0(void*, void*, void*) { return true; }

extern "C" void* fn_02146da8(const void*) { return 0; }

extern "C" bool fn_02146db0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02146dc4(void*) {}

extern "C" void* fn_02146dc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02146dd0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487cd8, data_10487cdc, data_1002cb30, Token,
                            data_10485ed4, data_10486d3c, data_1002cb20, Token, data_10485ed0,
                            data_10486d38, data_1002cb10);

extern "C" bool fn_02146dd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
