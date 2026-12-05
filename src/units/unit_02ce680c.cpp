#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce58e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ce5938(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dadc0[];

extern "C" void* fn_02ce5940(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101dadc0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" const float data_101dad58;

extern "C" bool fn_02ce59b0(void* p) {
    return *(float*)(*(char**)((char*)p + 0) + 6852) > data_101dad58;
}

extern "C" unsigned char data_101dad9c[];

extern "C" unsigned char data_101dada8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02ce6798(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dad9c;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dada8;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02ce6a34(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02ce6a40(void*) { return false; }

extern "C" bool fn_02ce6a48(void*) { return false; }

extern "C" bool fn_02ce6a50(void* p) { return true; }

extern "C" bool fn_02ce6a58(void*, void*) { return true; }

extern "C" bool fn_02ce6a60(void* p) { return false; }

extern "C" bool fn_02ce6a68(void* p) { return false; }

extern "C" bool fn_02ce6a70(void*) { return true; }

extern "C" void fn_02ce6a78(void*) {}

extern "C" void* fn_02ce6a7c(void*, void*) { return 0; }

extern "C" int fn_02ce6a84(const void*) { return 0; }

extern "C" bool fn_02ce6a8c(void*, void*, void*) { return true; }

extern "C" void* fn_02ce6a94(const void*) { return 0; }

extern "C" bool fn_02ce6a9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce6ab0(void*) {}

extern "C" void* fn_02ce6ab4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce6abc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049007c, data_10491118, data_101dad48, Pointer,
                            data_1048999c, data_104899a0, data_101dad38, Pointer, data_10487130,
                            data_10487158, data_101dad28, Token, data_10485ed4, data_10486d3c,
                            data_101dad18, Token, data_10485ed0, data_10486d38, data_101dad08);

extern "C" bool fn_02ce6ac4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
