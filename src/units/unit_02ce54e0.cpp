#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce4fa4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce4ff8(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dabfc[];

extern "C" void* fn_02ce5004(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101dabfc;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101dabdc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02ce54a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dabdc;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02ce5708(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce5714(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce5720(void*) { return false; }

extern "C" bool fn_02ce5728(void*) { return false; }

extern "C" bool fn_02ce5730(void* p) { return true; }

extern "C" bool fn_02ce5738(void*, void*) { return true; }

extern "C" bool fn_02ce5740(void* p) { return false; }

extern "C" bool fn_02ce5748(void* p) { return false; }

extern "C" bool fn_02ce5750(void*) { return true; }

extern "C" void fn_02ce5758(void*) {}

extern "C" void* fn_02ce575c(void*, void*) { return 0; }

extern "C" int fn_02ce5764(const void*) { return 0; }

extern "C" bool fn_02ce576c(void*, void*, void*) { return true; }

extern "C" void* fn_02ce5774(const void*) { return 0; }

extern "C" bool fn_02ce577c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce5790(void*) {}

extern "C" void* fn_02ce5794(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce579c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490078, data_10491114, data_101dab9c, Pointer,
                            data_1048999c, data_104899a0, data_101dab8c, Pointer, data_10487130,
                            data_10487158, data_101dab7c, Token, data_10485ed4, data_10486d3c,
                            data_101dab6c, Token, data_10485ed0, data_10486d38, data_101dab5c);

extern "C" bool fn_02ce57a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
