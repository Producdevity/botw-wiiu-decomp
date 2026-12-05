#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce0aa0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce0af4(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101da1a0[];

extern "C" void* fn_02ce0afc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101da1a0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101da18c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02ce1180(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101da18c;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02ce13e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce13f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce1400(void*) { return false; }

extern "C" bool fn_02ce1408(void*) { return false; }

extern "C" bool fn_02ce1410(void* p) { return true; }

extern "C" bool fn_02ce1418(void*, void*) { return true; }

extern "C" bool fn_02ce1420(void* p) { return false; }

extern "C" bool fn_02ce1428(void* p) { return false; }

extern "C" bool fn_02ce1430(void*) { return true; }

extern "C" void fn_02ce1438(void*) {}

extern "C" void* fn_02ce143c(void*, void*) { return 0; }

extern "C" int fn_02ce1444(const void*) { return 0; }

extern "C" bool fn_02ce144c(void*, void*, void*) { return true; }

extern "C" void* fn_02ce1454(const void*) { return 0; }

extern "C" bool fn_02ce145c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce1470(void*) {}

extern "C" void* fn_02ce1474(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce147c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490060, data_104910fc, data_101da138, Pointer,
                            data_1048999c, data_104899a0, data_101da128, Pointer, data_10487130,
                            data_10487158, data_101da108, Token, data_10485ed4, data_10486d3c,
                            data_101da0f8, Token, data_10485ed0, data_10486d38, data_101da0e8);

extern "C" bool fn_02ce1484(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
