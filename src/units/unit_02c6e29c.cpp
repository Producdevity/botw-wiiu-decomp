#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6d488(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6d4dc(void* p) { return *((unsigned char*)p + 16); }

extern "C" int data_101ca3b8;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02c6d4e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101ca3b8;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(40);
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
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
        *(unsigned*)((char*)member + 36) = 0;
    }
    return storage;
}

extern "C" bool fn_02c6e4c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6e4d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6e4dc(void* p) { return false; }

extern "C" bool fn_02c6e4e4(void* p) { return false; }

extern "C" bool fn_02c6e4ec(void* p) { return true; }

extern "C" bool fn_02c6e4f4(void* p) { return true; }

extern "C" bool fn_02c6e4fc(void* p) { return false; }

extern "C" bool fn_02c6e504(void* p) { return false; }

extern "C" bool fn_02c6e50c(void* p) { return true; }

extern "C" void* fn_02c6e518(void*, void*) { return 0; }

extern "C" int fn_02c6e520(const void*) { return 0; }

extern "C" bool fn_02c6e528(void* p) { return true; }

extern "C" void* fn_02c6e530(const void*) { return 0; }

extern "C" bool fn_02c6e538(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6e54c(void*) {}

extern "C" void* fn_02c6e550(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6e558(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe90, data_10490f04, data_101ca290, Pointer,
                            data_1048999c, data_104899a0, data_101ca280, Pointer, data_10487130,
                            data_10487158, data_101ca240, Token, data_10485ed4, data_10486d3c,
                            data_101ca230, Token, data_10485ed0, data_10486d38, data_101ca220);

extern "C" bool fn_02c6e560(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
