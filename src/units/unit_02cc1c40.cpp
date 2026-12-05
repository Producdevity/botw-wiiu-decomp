#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d63a8[];

extern "C" void* fn_02cc16b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d63a8;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_02d6b514(void*);

struct InferredObject;

extern "C" unsigned int fn_02d82148(const void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_02cc1b84(struct InferredObject** handle) {
    if (fn_02d82148(*handle) != 0) {
        fn_030ea2cc(handle);
    }
    fn_02d6b514(*handle);
}

extern "C" unsigned char data_101d6384[];

extern "C" unsigned char data_101d6390[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cc1bcc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d6384;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d6390;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02cc1e68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc1e74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc1e80(void*) { return false; }

extern "C" bool fn_02cc1e88(void*) { return false; }

extern "C" bool fn_02cc1e90(void* p) { return true; }

extern "C" bool fn_02cc1e98(void*, void*) { return true; }

extern "C" bool fn_02cc1ea0(void* p) { return false; }

extern "C" bool fn_02cc1ea8(void* p) { return false; }

extern "C" bool fn_02cc1eb0(void*) { return true; }

extern "C" void fn_02cc1eb8(void*) {}

extern "C" void* fn_02cc1ebc(void*, void*) { return 0; }

extern "C" int fn_02cc1ec4(const void*) { return 0; }

extern "C" bool fn_02cc1ecc(void*, void*, void*) { return true; }

extern "C" void* fn_02cc1ed4(const void*) { return 0; }

extern "C" bool fn_02cc1edc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc1ef0(void*) {}

extern "C" void* fn_02cc1ef4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc1efc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffe0, data_10491080, data_101d6358, Pointer,
                            data_1048999c, data_104899a0, data_101d6348, Pointer, data_10487130,
                            data_10487158, data_101d6338, Token, data_10485ed4, data_10486d3c,
                            data_101d6328, Token, data_10485ed0, data_10486d38, data_101d6318);

extern "C" bool fn_02cc1f04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
