#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020cf4c0(void*, const void*);

extern "C" unsigned char data_1001941c[];

extern "C" void* fn_020cf174(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020cf4c0(storage, a);
    *(const void**)((char*)storage + 12) = data_1001941c;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_020cf58c(void* object, unsigned flags);

extern "C" void fn_020cf1e0(void* object, unsigned flags) {
    teardown::destroy<fn_020cf58c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_020cfa10(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10019404;

extern "C" void fn_020cf27c(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020cfa10(object);
    pair.shared = &data_10263910;
    pair.data = &data_10019404;
    fn_030e9be0(object, (char*)object + 0x2C, &pair.data);
}

extern "C" bool fn_020cf324(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cf330(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cf33c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cf348(void*) { return false; }

extern "C" bool fn_020cf350(void*) { return false; }

extern "C" bool fn_020cf358(void* p) { return true; }

extern "C" bool fn_020cf360(void* p) { return false; }

extern "C" bool fn_020cf368(void* p) { return false; }

extern "C" bool fn_020cf370(void*) { return true; }

extern "C" void fn_020cf378(void*) {}

extern "C" void* fn_020cf37c(void*, void*) { return 0; }

extern "C" int fn_020cf384(const void*) { return 0; }

extern "C" bool fn_020cf38c(void*, void*, void*) { return true; }

extern "C" void* fn_020cf394(const void*) { return 0; }

extern "C" bool fn_020cf39c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cf3b0(void*) {}

extern "C" void* fn_020cf3b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cf3bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487548, data_1048754c, data_100193f4, Pointer,
                            data_10487540, data_10487544, data_100193e4, Pointer, data_10485ed4,
                            data_10486d3c, data_100193d4, Pointer, data_10485ed0, data_10486d38,
                            data_100193c4);

extern "C" bool fn_020cf3c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
