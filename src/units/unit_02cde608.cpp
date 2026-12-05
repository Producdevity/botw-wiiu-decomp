#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cddbf4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cddc48(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d9abc[];

extern "C" void* fn_02cddc50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d9abc;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_02cde830(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cde874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cde880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cde88c(void*) { return false; }

extern "C" bool fn_02cde894(void*) { return false; }

extern "C" bool fn_02cde89c(void* p) { return true; }

extern "C" bool fn_02cde8a4(void*, void*) { return true; }

extern "C" bool fn_02cde8ac(void* p) { return false; }

extern "C" bool fn_02cde8b4(void* p) { return false; }

extern "C" bool fn_02cde8bc(void*) { return true; }

extern "C" void fn_02cde8c4(void*) {}

extern "C" void* fn_02cde8c8(void*, void*) { return 0; }

extern "C" int fn_02cde8d0(const void*) { return 0; }

extern "C" bool fn_02cde8d8(void*, void*, void*) { return true; }

extern "C" void* fn_02cde8e0(const void*) { return 0; }

extern "C" bool fn_02cde8e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cde8fc(void*) {}

extern "C" void* fn_02cde900(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdea98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490050, data_104910ec, data_101d9a90, Pointer,
                            data_1048999c, data_104899a0, data_101d9a80, Pointer, data_10487130,
                            data_10487158, data_101d9a60, Token, data_10485ed4, data_10486d3c,
                            data_101d9a50, Token, data_10485ed0, data_10486d38, data_101d9a40);

extern "C" bool fn_02cdeab0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
