#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6c8bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6c910(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101ca100[];

extern "C" void* fn_02c6c918(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101ca100;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" unsigned char data_101ca0e8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c6d044(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca0e8;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c6d2ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6d2b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6d2c4(void*) { return false; }

extern "C" bool fn_02c6d2cc(void*) { return false; }

extern "C" bool fn_02c6d2d4(void* p) { return true; }

extern "C" bool fn_02c6d2dc(void*, void*) { return true; }

extern "C" bool fn_02c6d2e4(void* p) { return false; }

extern "C" bool fn_02c6d2ec(void* p) { return false; }

extern "C" bool fn_02c6d2f4(void*) { return true; }

extern "C" void fn_02c6d2fc(void*) {}

extern "C" void* fn_02c6d300(void*, void*) { return 0; }

extern "C" int fn_02c6d308(const void*) { return 0; }

extern "C" bool fn_02c6d310(void*, void*, void*) { return true; }

extern "C" void* fn_02c6d318(const void*) { return 0; }

extern "C" bool fn_02c6d320(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6d334(void*) {}

extern "C" void* fn_02c6d338(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6d340(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe8c, data_10490f00, data_101ca0b4, Pointer,
                            data_1048999c, data_104899a0, data_101ca0a4, Pointer, data_10487130,
                            data_10487158, data_101ca064, Token, data_10485ed4, data_10486d3c,
                            data_101ca054, Token, data_10485ed0, data_10486d38, data_101ca044);

extern "C" bool fn_02c6d348(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
