#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02ccc6e4(void* storage) {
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

extern "C" int data_101d782c;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02ccc724(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101d782c;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(36);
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
    }
    return storage;
}

extern "C" bool fn_02ccfabc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ccfac8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ccfad4(void* p) { return false; }

extern "C" bool fn_02ccfadc(void* p) { return false; }

extern "C" bool fn_02ccfae4(void* p) { return true; }

extern "C" bool fn_02ccfaec(void* p) { return true; }

extern "C" bool fn_02ccfaf4(void* p) { return false; }

extern "C" bool fn_02ccfafc(void* p) { return false; }

extern "C" bool fn_02ccfb04(void* p) { return true; }

extern "C" void* fn_02ccfb10(void*, void*) { return 0; }

extern "C" int fn_02ccfb18(const void*) { return 0; }

extern "C" bool fn_02ccfb20(void* p) { return true; }

extern "C" void* fn_02ccfb28(const void*) { return 0; }

extern "C" bool fn_02ccfb30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ccfb44(void*) {}

extern "C" void* fn_02ccfb48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ccfb50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fffc, data_1049109c, data_101d7670, Pointer,
                            data_1048999c, data_104899a0, data_101d7660, Pointer, data_10487130,
                            data_10487158, data_101d7620, Token, data_10485ed4, data_10486d3c,
                            data_101d7610, Token, data_10485ed0, data_10486d38, data_101d7600);

extern "C" bool fn_02ccfb68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
