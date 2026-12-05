#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10084560[];

extern "C" void* fn_02319e58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10084560;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    *(unsigned char*)((char*)storage + 25) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02319ed0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231a5b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0231a5fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0231a640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231a64c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231a658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231a664(void*) { return false; }

extern "C" bool fn_0231a66c(void*) { return false; }

extern "C" bool fn_0231a674(void* p) { return true; }

extern "C" bool fn_0231a67c(void* p) { return false; }

extern "C" bool fn_0231a684(void* p) { return false; }

extern "C" bool fn_0231a68c(void*) { return true; }

extern "C" void fn_0231a694(void*) {}

extern "C" void* fn_0231a698(void*, void*) { return 0; }

extern "C" int fn_0231a6a0(const void*) { return 0; }

extern "C" bool fn_0231a6a8(void*, void*, void*) { return true; }

extern "C" void* fn_0231a6b0(const void*) { return 0; }

extern "C" bool fn_0231a6b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231a6cc(void*) {}

extern "C" void* fn_0231a6d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231a9f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d68, data_10489d6c, data_100844e4, Token,
                            data_10485ed4, data_10486d3c, data_100844d4, Token, data_10485ed0,
                            data_10486d38, data_100844c4);

extern "C" bool fn_0231aa00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
