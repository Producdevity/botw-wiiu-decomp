#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10039a90[];

extern "C" void* fn_02188fa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10039a90;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02189010(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02189064(void* p) { return true; }

extern "C" void fn_030ea1f4(void*, void*, void*);

extern "C" unsigned char data_10039a70[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02189484(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10039a70;
    }
    fn_030ea1f4(self, (char*)self + 16, &key);
}

extern "C" bool fn_0218979c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021897a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021897b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021897c0(void* p) { return false; }

extern "C" bool fn_021897c8(void* p) { return false; }

extern "C" bool fn_021897d0(void* p) { return true; }

extern "C" bool fn_021897d8(void* p) { return false; }

extern "C" bool fn_021897e0(void* p) { return false; }

extern "C" bool fn_021897e8(void* p) { return true; }

extern "C" void* fn_021897f4(void*, void*) { return 0; }

extern "C" int fn_021897fc(const void*) { return 0; }

extern "C" bool fn_02189804(void* p) { return true; }

extern "C" void* fn_0218980c(const void*) { return 0; }

extern "C" bool fn_02189814(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02189828(void*) {}

extern "C" void* fn_0218982c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02189834(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104881b4, data_104881b0, data_10039a00, Token,
                            data_10485ed4, data_10486d3c, data_100399f0, Token, data_10485ed0,
                            data_10486d38, data_100399e0);

extern "C" bool fn_0218983c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
