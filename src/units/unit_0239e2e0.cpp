#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10099c54[];

extern "C" void* fn_0239e138(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10099c54;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239e19c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0239e1f0(void*, void*) { return true; }

extern "C" void fn_0239e2d8(void*) {}

extern "C" bool fn_0239e9f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239ea04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239ea10(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239ea1c(void*) { return false; }

extern "C" bool fn_0239ea24(void*) { return false; }

extern "C" bool fn_0239ea2c(void* p) { return true; }

extern "C" bool fn_0239ea34(void* p) { return false; }

extern "C" bool fn_0239ea3c(void* p) { return false; }

extern "C" bool fn_0239ea44(void*) { return true; }

extern "C" void fn_0239ea4c(void*) {}

extern "C" void* fn_0239ea50(void*, void*) { return 0; }

extern "C" int fn_0239ea58(const void*) { return 0; }

extern "C" bool fn_0239ea60(void*, void*, void*) { return true; }

extern "C" void* fn_0239ea68(const void*) { return 0; }

extern "C" bool fn_0239ea70(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239ea84(void*) {}

extern "C" void* fn_0239ea88(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239ea90(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a474, data_1048a478, data_10099a50, Token,
                            data_10485ed4, data_10486d3c, data_10099a40, Token, data_10485ed0,
                            data_10486d38, data_10099a30);

extern "C" bool fn_0239ea98(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
