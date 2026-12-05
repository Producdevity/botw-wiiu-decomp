#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10081f14[];

extern "C" void* fn_0230e6ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10081f14;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230e750(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_03075d54(void* context);

extern "C" int fn_0230e7a4(void* context) {
    fn_03075d54(context);
    return true;
}

extern "C" bool fn_0230e9dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230e9e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230e9f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230ea00(void*) { return false; }

extern "C" bool fn_0230ea08(void*) { return false; }

extern "C" bool fn_0230ea10(void*, void*) { return true; }

extern "C" void fn_0230ea1c(void*) {}

extern "C" bool fn_0230ea24(void* p) { return false; }

extern "C" bool fn_0230ea2c(void* p) { return false; }

extern "C" bool fn_0230ea34(void*) { return true; }

extern "C" void fn_0230ea3c(void*) {}

extern "C" void* fn_0230ea40(void*, void*) { return 0; }

extern "C" int fn_0230ea48(const void*) { return 0; }

extern "C" bool fn_0230ea50(void*, void*, void*) { return true; }

extern "C" void* fn_0230ea58(const void*) { return 0; }

extern "C" bool fn_0230ea60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230ea74(void*) {}

extern "C" void* fn_0230ea78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230ea84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c98, data_10489c9c, data_10081ef0, Token,
                            data_10485ed4, data_10486d3c, data_10081ee0, Token, data_10485ed0,
                            data_10486d38, data_10081ed0);

extern "C" bool fn_0230ea8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
