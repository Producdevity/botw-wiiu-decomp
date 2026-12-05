#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10043588[];

extern "C" void* fn_021c2664(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10043588;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c26d0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c2724(void*, void*) { return true; }

extern "C" void fn_021c2768(void*) {}

extern "C" unsigned data_104a9864;

extern "C" float data_104a9868;

extern "C" float data_104a986c;

extern "C" unsigned data_104a9870;

extern "C" const float data_10043580;

extern "C" const float data_10043584;

extern "C" void fn_021c28d4() {
    data_104a9864 = 0;
    data_104a9868 = data_10043580;
    data_104a986c = data_10043584;
    data_104a9870 = 0x8004efu;
}

extern "C" bool fn_021c2914(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c2958(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c2964(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c2970(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c297c(void*) { return false; }

extern "C" bool fn_021c2984(void*) { return false; }

extern "C" bool fn_021c298c(void* p) { return true; }

extern "C" bool fn_021c2994(void* p) { return false; }

extern "C" bool fn_021c299c(void* p) { return false; }

extern "C" bool fn_021c29a4(void*) { return true; }

extern "C" void fn_021c29ac(void*) {}

extern "C" void* fn_021c29b0(void*, void*) { return 0; }

extern "C" int fn_021c29b8(const void*) { return 0; }

extern "C" bool fn_021c29c0(void*, void*, void*) { return true; }

extern "C" void* fn_021c29c8(const void*) { return 0; }

extern "C" bool fn_021c29d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c29e4(void*) {}

extern "C" void* fn_021c29e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c2b80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488570, data_10488574, data_10043564, Token,
                            data_10485ed4, data_10486d3c, data_10043554, Token, data_10485ed0,
                            data_10486d38, data_10043544);

extern "C" bool fn_021c2b88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
