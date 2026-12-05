#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b1d14[];

extern "C" void* fn_02427774(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100b1d14;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024277e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_02427834(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_100b1cfc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02427e28(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b1cfc;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" bool fn_02428090(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242809c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024280a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024280b4(void*) { return false; }

extern "C" bool fn_024280bc(void*) { return false; }

extern "C" bool fn_024280c4(void* p) { return true; }

extern "C" bool fn_024280cc(void*, void*) { return true; }

extern "C" bool fn_024280d4(void* p) { return false; }

extern "C" bool fn_024280dc(void* p) { return false; }

extern "C" bool fn_024280e4(void*) { return true; }

extern "C" void fn_024280ec(void*) {}

extern "C" void* fn_024280f0(void*, void*) { return 0; }

extern "C" int fn_024280f8(const void*) { return 0; }

extern "C" bool fn_02428100(void*, void*, void*) { return true; }

extern "C" void* fn_02428108(const void*) { return 0; }

extern "C" bool fn_02428110(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02428124(void*) {}

extern "C" void* fn_02428128(const void*, unsigned int) { return 0; }

extern "C" bool fn_02428130(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ac68, data_1048ac64, data_100b1cac, Token,
                            data_10485ed4, data_10486d3c, data_100b1c9c, Token, data_10485ed0,
                            data_10486d38, data_100b1c8c);

extern "C" bool fn_02428138(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
