#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a999c[];

extern "C" void* fn_032d56bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a999c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d572c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d5780(void*, void*) { return true; }

extern "C" unsigned char data_102a9988[];

extern "C" unsigned char data_102a9970[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_032d5ac8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a9988;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a9970;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" unsigned data_1054d404;

extern "C" float data_1054d408;

extern "C" float data_1054d40c;

extern "C" unsigned data_1054d410;

extern "C" const float data_102a9994;

extern "C" const float data_102a9998;

extern "C" void fn_032d5b3c() {
    data_1054d404 = 0;
    data_1054d408 = data_102a9994;
    data_1054d40c = data_102a9998;
    data_1054d410 = 0x8004efu;
}

extern "C" bool fn_032d5b7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d5b88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d5b94(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d5ba0(void*) { return false; }

extern "C" bool fn_032d5ba8(void*) { return false; }

extern "C" bool fn_032d5bb0(void* p) { return true; }

extern "C" bool fn_032d5bb8(void* p) { return false; }

extern "C" bool fn_032d5bc0(void* p) { return false; }

extern "C" bool fn_032d5bc8(void*) { return true; }

extern "C" void fn_032d5bd0(void*) {}

extern "C" void* fn_032d5bd4(void*, void*) { return 0; }

extern "C" int fn_032d5bdc(const void*) { return 0; }

extern "C" bool fn_032d5be4(void*, void*, void*) { return true; }

extern "C" void* fn_032d5bec(const void*) { return 0; }

extern "C" bool fn_032d5bf4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d5c08(void*) {}

extern "C" void* fn_032d5c0c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d5c14(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe00, data_10492d14, data_102a9950, Token,
                            data_10485ed4, data_10486d3c, data_102a9940, Token, data_10485ed0,
                            data_10486d38, data_102a9930);

extern "C" bool fn_032d5c1c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
