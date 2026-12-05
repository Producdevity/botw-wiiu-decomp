#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce00b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce010c(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d9fe0[];

extern "C" void* fn_02ce0118(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d9fe0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101d9fc8[];

extern "C" unsigned char data_101d9fbc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02ce0628(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9fc8;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9fbc;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02ce08c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce08d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce08dc(void*) { return false; }

extern "C" bool fn_02ce08e4(void*) { return false; }

extern "C" bool fn_02ce08ec(void* p) { return true; }

extern "C" bool fn_02ce08f4(void*, void*) { return true; }

extern "C" bool fn_02ce08fc(void* p) { return false; }

extern "C" bool fn_02ce0904(void* p) { return false; }

extern "C" bool fn_02ce090c(void*) { return true; }

extern "C" void fn_02ce0914(void*) {}

extern "C" void* fn_02ce0918(void*, void*) { return 0; }

extern "C" int fn_02ce0920(const void*) { return 0; }

extern "C" bool fn_02ce0928(void*, void*, void*) { return true; }

extern "C" void* fn_02ce0930(const void*) { return 0; }

extern "C" bool fn_02ce0938(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce094c(void*) {}

extern "C" void* fn_02ce0950(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce0958(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049005c, data_104910f8, data_101d9f70, Pointer,
                            data_1048999c, data_104899a0, data_101d9f60, Pointer, data_10487130,
                            data_10487158, data_101d9f40, Token, data_10485ed4, data_10486d3c,
                            data_101d9f30, Token, data_10485ed0, data_10486d38, data_101d9f20);

extern "C" bool fn_02ce0960(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
