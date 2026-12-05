#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce340c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce3460(const unsigned char*) { return false; }

extern "C" void fn_02ce3468(void*) {}

extern "C" int data_101daa3c;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02ce346c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101daa3c;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(28);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
    }
    return storage;
}

extern "C" bool fn_02ce4dc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce4dd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce4de0(void* p) { return false; }

extern "C" bool fn_02ce4de8(void* p) { return false; }

extern "C" bool fn_02ce4df0(void* p) { return true; }

extern "C" bool fn_02ce4df8(void* p) { return true; }

extern "C" bool fn_02ce4e00(void* p) { return false; }

extern "C" bool fn_02ce4e08(void* p) { return false; }

extern "C" bool fn_02ce4e10(void* p) { return true; }

extern "C" void* fn_02ce4e1c(void*, void*) { return 0; }

extern "C" int fn_02ce4e24(const void*) { return 0; }

extern "C" bool fn_02ce4e2c(void* p) { return true; }

extern "C" void* fn_02ce4e34(const void*) { return 0; }

extern "C" bool fn_02ce4e3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce4e50(void*) {}

extern "C" void* fn_02ce4e54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce4e5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490074, data_10491110, data_101da960, Pointer,
                            data_1048999c, data_104899a0, data_101da950, Pointer, data_10487130,
                            data_10487158, data_101da940, Token, data_10485ed4, data_10486d3c,
                            data_101da930, Token, data_10485ed0, data_10486d38, data_101da920);

extern "C" bool fn_02ce4e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
