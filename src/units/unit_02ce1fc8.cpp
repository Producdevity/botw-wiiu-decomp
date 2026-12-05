#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce1b50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce1ba4(const unsigned char*) { return false; }

extern "C" void fn_02ce1bac(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101da4b0[];

extern "C" void* fn_02ce1bb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101da4b0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101da494[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02ce1f88(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101da494;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02ce21f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce21fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce2208(void*) { return false; }

extern "C" bool fn_02ce2210(void*) { return false; }

extern "C" bool fn_02ce2218(void* p) { return true; }

extern "C" bool fn_02ce2220(void*, void*) { return true; }

extern "C" bool fn_02ce2228(void* p) { return false; }

extern "C" bool fn_02ce2230(void* p) { return false; }

extern "C" bool fn_02ce2238(void*) { return true; }

extern "C" void fn_02ce2240(void*) {}

extern "C" void* fn_02ce2244(void*, void*) { return 0; }

extern "C" int fn_02ce224c(const void*) { return 0; }

extern "C" bool fn_02ce2254(void*, void*, void*) { return true; }

extern "C" void* fn_02ce225c(const void*) { return 0; }

extern "C" bool fn_02ce2264(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce2278(void*) {}

extern "C" void* fn_02ce227c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce2284(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490068, data_10491104, data_101da470, Pointer,
                            data_1048999c, data_104899a0, data_101da460, Pointer, data_10487130,
                            data_10487158, data_101da450, Token, data_10485ed4, data_10486d3c,
                            data_101da440, Token, data_10485ed0, data_10486d38, data_101da430);

extern "C" bool fn_02ce228c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
