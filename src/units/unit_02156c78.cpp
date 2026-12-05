#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002fe98[];

extern "C" void* fn_02156b88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002fe98;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02156bec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02156c6c(void*, void*) { return true; }

extern "C" unsigned data_104a2a14;

extern "C" float data_104a2a18;

extern "C" float data_104a2a1c;

extern "C" unsigned data_104a2a20;

extern "C" const float data_1002fe90;

extern "C" const float data_1002fe94;

extern "C" void fn_02156c78() {
    data_104a2a14 = 0;
    data_104a2a18 = data_1002fe90;
    data_104a2a1c = data_1002fe94;
    data_104a2a20 = 0x8004efu;
}

extern "C" bool fn_02156cb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02156cc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02156cd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02156cdc(void*) { return false; }

extern "C" bool fn_02156ce4(void*) { return false; }

extern "C" void fn_02156cf0(void*) {}

extern "C" bool fn_02156cf4(void* p) { return false; }

extern "C" bool fn_02156cfc(void* p) { return false; }

extern "C" bool fn_02156d04(void*) { return true; }

extern "C" void fn_02156d0c(void*) {}

extern "C" void* fn_02156d10(void*, void*) { return 0; }

extern "C" int fn_02156d18(const void*) { return 0; }

extern "C" bool fn_02156d20(void*, void*, void*) { return true; }

extern "C" void* fn_02156d28(const void*) { return 0; }

extern "C" bool fn_02156d30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02156d44(void*) {}

extern "C" void* fn_02156d48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02156d54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e18, data_10487e1c, data_1002fe80, Token,
                            data_10485ed4, data_10486d3c, data_1002fe70, Token, data_10485ed0,
                            data_10486d38, data_1002fe60);

extern "C" bool fn_02156d5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
