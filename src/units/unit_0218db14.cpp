#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003a654[];

extern "C" void* fn_0218d7e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003a654;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0218d854(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0218d8a8(void*, void*) { return true; }

extern "C" void fn_0218d8b0(void* object);

extern "C" void fn_030ea2cc(void* object);

extern "C" void fn_0218da64(void* object) {
    __schedule_barrier();
    fn_0218d8b0(object);
    fn_030ea2cc(object);
}

extern "C" void fn_0218da9c(void*) {}

extern "C" unsigned char data_1003a630[];

extern "C" unsigned char data_1003a61c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0218daa0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003a630;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003a61c;
    }
    fn_030ea284(self, (char*)self + 20, &key);
}

extern "C" bool fn_0218dd28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218dd34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218dd40(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218dd4c(void*) { return false; }

extern "C" bool fn_0218dd54(void*) { return false; }

extern "C" bool fn_0218dd5c(void* p) { return true; }

extern "C" bool fn_0218dd64(void* p) { return false; }

extern "C" bool fn_0218dd6c(void* p) { return false; }

extern "C" bool fn_0218dd74(void*) { return true; }

extern "C" void fn_0218dd7c(void*) {}

extern "C" void* fn_0218dd80(void*, void*) { return 0; }

extern "C" int fn_0218dd88(const void*) { return 0; }

extern "C" bool fn_0218dd90(void*, void*, void*) { return true; }

extern "C" void* fn_0218dd98(const void*) { return 0; }

extern "C" bool fn_0218dda0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218ddb4(void*) {}

extern "C" void* fn_0218ddb8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218ddc0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488204, data_10488208, data_1003a5ec, Token,
                            data_10485ed4, data_10486d3c, data_1003a5dc, Token, data_10485ed0,
                            data_10486d38, data_1003a5cc);

extern "C" bool fn_0218ddc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
