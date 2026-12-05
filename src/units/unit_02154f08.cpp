#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002fa08[];

extern "C" void* fn_02154cbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002fa08;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02154d2c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02154e8c(void*, void*) { return true; }

extern "C" unsigned char data_1002f9f0[];

extern "C" unsigned char data_1002f9e8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02154e94(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002f9f0;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002f9e8;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104a28b4;

extern "C" float data_104a28b8;

extern "C" float data_104a28bc;

extern "C" unsigned data_104a28c0;

extern "C" const float data_1002fa00;

extern "C" const float data_1002fa04;

extern "C" void fn_02154f08() {
    data_104a28b4 = 0;
    data_104a28b8 = data_1002fa00;
    data_104a28bc = data_1002fa04;
    data_104a28c0 = 0x8004efu;
}

extern "C" bool fn_02154f48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02154f54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02154f60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02154f6c(void*) { return false; }

extern "C" bool fn_02154f74(void*) { return false; }

extern "C" void fn_02154f80(void*) {}

extern "C" bool fn_02154f84(void* p) { return false; }

extern "C" bool fn_02154f8c(void* p) { return false; }

extern "C" bool fn_02154f94(void*) { return true; }

extern "C" void fn_02154f9c(void*) {}

extern "C" void* fn_02154fa0(void*, void*) { return 0; }

extern "C" int fn_02154fa8(const void*) { return 0; }

extern "C" bool fn_02154fb0(void*, void*, void*) { return true; }

extern "C" void* fn_02154fb8(const void*) { return 0; }

extern "C" bool fn_02154fc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02154fd4(void*) {}

extern "C" void* fn_02154fd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02154fe4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e00, data_10487e04, data_1002f9d8, Token,
                            data_10485ed4, data_10486d3c, data_1002f9c8, Token, data_10485ed0,
                            data_10486d38, data_1002f9b8);

extern "C" bool fn_02154fec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
