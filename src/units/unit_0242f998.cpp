#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0242f3a8(void* p) { return true; }

extern "C" bool fn_0242f598(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242f5a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242f5b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242f5bc(void* p) { return false; }

extern "C" bool fn_0242f5c4(void* p) { return false; }

extern "C" bool fn_0242f5cc(void* p) { return true; }

extern "C" bool fn_0242f5d4(void* p) { return false; }

extern "C" bool fn_0242f5dc(void* p) { return false; }

extern "C" bool fn_0242f5e4(void* p) { return true; }

extern "C" void* fn_0242f5f0(void*, void*) { return 0; }

extern "C" int fn_0242f5f8(const void*) { return 0; }

extern "C" bool fn_0242f600(void* p) { return true; }

extern "C" void* fn_0242f608(const void*) { return 0; }

extern "C" bool fn_0242f610(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242f624(void*) {}

extern "C" void* fn_0242f628(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242f630(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad24, data_1048ad28, data_100b3894, Token,
                            data_10485ed4, data_10486d3c, data_100b3884, Token, data_10485ed0,
                            data_10486d38, data_100b3874);

extern "C" bool fn_0242f638(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242f6f4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b3a80[];

extern "C" void* fn_0242f748(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b3a80;
    return storage;
}

extern "C" void fn_0242f7ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0242f98c(void*, void*) { return true; }

extern "C" bool fn_0242fbc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242fbcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242fbd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242fbe4(void*) { return false; }

extern "C" bool fn_0242fbec(void*) { return false; }

extern "C" void fn_0242fbf8(void*) {}

extern "C" bool fn_0242fbfc(void* p) { return false; }

extern "C" bool fn_0242fc04(void* p) { return false; }

extern "C" bool fn_0242fc0c(void*) { return true; }

extern "C" void fn_0242fc14(void*) {}

extern "C" void* fn_0242fc18(void*, void*) { return 0; }

extern "C" int fn_0242fc20(const void*) { return 0; }

extern "C" bool fn_0242fc28(void*, void*, void*) { return true; }

extern "C" void* fn_0242fc30(const void*) { return 0; }

extern "C" bool fn_0242fc38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242fc4c(void*) {}

extern "C" void* fn_0242fc50(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242fc5c(void*, const void*) { return true; }
