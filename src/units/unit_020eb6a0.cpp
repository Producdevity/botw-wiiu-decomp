#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020eb4a4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020ea474(void*, const void*);

extern "C" unsigned char data_1001d654[];

extern "C" void* fn_020eb4ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020ea474(storage, a);
    *(const void**)((char*)storage + 12) = data_1001d654;
    *(unsigned*)((char*)storage + 76) = 0;
    *(unsigned*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" void fn_020ea5bc(void* object, unsigned flags);

extern "C" void fn_020eb51c(void* object, unsigned flags) {
    teardown::destroy<fn_020ea5bc, 0, 0>(object, flags);
}

extern "C" unsigned char data_1001d63c[];

extern "C" unsigned char data_1001d634[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020eb244(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_020eb618(void* self) {
    SafeString key;
    if (true) {
        fn_020eb244(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001d63c;
        fn_030e9d18(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001d634;
    }
    fn_030e9c7c(self, (char*)self + 80, &key);
}

extern "C" bool fn_020eb700(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020eb70c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020eb718(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020eb724(void*) { return false; }

extern "C" bool fn_020eb72c(void* p) { return true; }

extern "C" bool fn_020eb734(void* p) { return false; }

extern "C" bool fn_020eb73c(void* p) { return false; }

extern "C" void fn_020eb744(void*) {}

extern "C" void* fn_020eb748(void*, void*) { return 0; }

extern "C" int fn_020eb750(const void*) { return 0; }

extern "C" bool fn_020eb758(void*, void*, void*) { return true; }

extern "C" void* fn_020eb760(const void*) { return 0; }

extern "C" bool fn_020eb768(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020eb77c(void*) {}

extern "C" void* fn_020eb780(const void*, unsigned int) { return 0; }

extern "C" bool fn_020eb788(void*, const void*) { return true; }

extern "C" bool fn_020eb798(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104876e0, data_104876e4, data_1001d624, Pointer,
                            data_10486d68, data_10486d6c, data_1001d614, Pointer, data_10485ed4,
                            data_10486d3c, data_1001d604, Pointer, data_10485ed0, data_10486d38,
                            data_1001d5f4);

extern "C" bool fn_020eb7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
