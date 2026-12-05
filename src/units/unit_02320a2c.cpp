#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10085a80[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02320484(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10085a80;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02320524(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02320c54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02320c60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02320c6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02320c78(void* p) { return false; }

extern "C" bool fn_02320c80(void* p) { return false; }

extern "C" bool fn_02320c88(void* p) { return true; }

extern "C" bool fn_02320c94(void* p) { return false; }

extern "C" bool fn_02320c9c(void* p) { return false; }

extern "C" bool fn_02320ca4(void* p) { return true; }

extern "C" void* fn_02320cb0(void*, void*) { return 0; }

extern "C" int fn_02320cb8(const void*) { return 0; }

extern "C" bool fn_02320cc0(void* p) { return true; }

extern "C" void* fn_02320cc8(const void*) { return 0; }

extern "C" bool fn_02320cd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02320ce4(void*) {}

extern "C" void* fn_02320ce8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02320ea0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489df0, data_10489df4, data_10085a20, Token,
                            data_10485ed4, data_10486d3c, data_10085a10, Token, data_10485ed0,
                            data_10486d38, data_10085a00);

extern "C" bool fn_02320ea8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
