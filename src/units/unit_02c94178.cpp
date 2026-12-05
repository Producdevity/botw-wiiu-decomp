#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c93cb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c93d04(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02c93d0c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cfdb0[];

extern "C" void* fn_02c93d14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101cfdb0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101cfd94[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02c94138(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cfd94;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c943a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c943ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c943b8(void*) { return false; }

extern "C" bool fn_02c943c0(void*) { return false; }

extern "C" bool fn_02c943c8(void* p) { return true; }

extern "C" bool fn_02c943d0(void*, void*) { return true; }

extern "C" bool fn_02c943d8(void* p) { return false; }

extern "C" bool fn_02c943e0(void* p) { return false; }

extern "C" bool fn_02c943e8(void*) { return true; }

extern "C" void fn_02c943f0(void*) {}

extern "C" void* fn_02c943f4(void*, void*) { return 0; }

extern "C" int fn_02c943fc(const void*) { return 0; }

extern "C" bool fn_02c94404(void*, void*, void*) { return true; }

extern "C" void* fn_02c9440c(const void*) { return 0; }

extern "C" bool fn_02c94414(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c94428(void*) {}

extern "C" void* fn_02c9442c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c94434(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff2c, data_10490fcc, data_101cfd6c, Pointer,
                            data_1048999c, data_104899a0, data_101cfd5c, Pointer, data_10487130,
                            data_10487158, data_101cfd4c, Token, data_10485ed4, data_10486d3c,
                            data_101cfd3c, Token, data_10485ed0, data_10486d38, data_101cfd2c);

extern "C" bool fn_02c9443c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
