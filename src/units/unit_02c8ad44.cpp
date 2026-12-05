#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8aa54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c8aaa8(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c8aab0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101ce3b0[];

extern "C" void* fn_02c8aaf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101ce3b0;
    return storage;
}

extern "C" void fn_02c8ab54(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02c8aba8(void*, void*) { return true; }

extern "C" void fn_02c8ad3c(void*) {}

extern "C" bool fn_02c8af6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8af78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8af84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c8af90(void*) { return false; }

extern "C" bool fn_02c8af98(void*) { return false; }

extern "C" bool fn_02c8afa0(void* p) { return true; }

extern "C" bool fn_02c8afa8(void* p) { return false; }

extern "C" bool fn_02c8afb0(void* p) { return false; }

extern "C" bool fn_02c8afb8(void*) { return true; }

extern "C" void fn_02c8afc0(void*) {}

extern "C" void* fn_02c8afc4(void*, void*) { return 0; }

extern "C" int fn_02c8afcc(const void*) { return 0; }

extern "C" bool fn_02c8afd4(void*, void*, void*) { return true; }

extern "C" void* fn_02c8afdc(const void*) { return 0; }

extern "C" bool fn_02c8afe4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8aff8(void*) {}

extern "C" void* fn_02c8affc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8b004(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fef8, data_10490f98, data_101ce38c, Pointer,
                            data_1048999c, data_104899a0, data_101ce37c, Pointer, data_10487130,
                            data_10487158, data_101ce33c, Token, data_10485ed4, data_10486d3c,
                            data_101ce32c, Token, data_10485ed0, data_10486d38, data_101ce31c);

extern "C" bool fn_02c8b00c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
