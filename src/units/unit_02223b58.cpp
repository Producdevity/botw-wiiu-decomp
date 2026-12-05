#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1005a308[];

extern "C" void* fn_02223948(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1005a308;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022239b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02223a0c(void*, void*) { return true; }

extern "C" void fn_02223a14(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_02223ae0(void*) {}

extern "C" unsigned char data_1005a2e0[];

extern "C" unsigned char data_1005a2f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02223ae4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a2e0;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a2f0;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02223bac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02223bb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02223bc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02223bd0(void*) { return false; }

extern "C" bool fn_02223bd8(void*) { return false; }

extern "C" bool fn_02223be0(void* p) { return true; }

extern "C" bool fn_02223be8(void* p) { return false; }

extern "C" bool fn_02223bf0(void* p) { return false; }

extern "C" bool fn_02223bf8(void*) { return true; }

extern "C" void fn_02223c00(void*) {}

extern "C" void* fn_02223c04(void*, void*) { return 0; }

extern "C" int fn_02223c0c(const void*) { return 0; }

extern "C" bool fn_02223c14(void*, void*, void*) { return true; }

extern "C" void* fn_02223c1c(const void*) { return 0; }

extern "C" bool fn_02223c24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02223c38(void*) {}

extern "C" void* fn_02223c3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02223c44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488e04, data_10488e08, data_1005a2d0, Token,
                            data_10485ed4, data_10486d3c, data_1005a2c0, Token, data_10485ed0,
                            data_10486d38, data_1005a2b0);

extern "C" bool fn_02223c4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
