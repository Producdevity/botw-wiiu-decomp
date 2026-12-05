#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cad80c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cad860(void* p) { return *((unsigned char*)p + 16); }

extern "C" int data_101d3d48;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02cad868(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101d3d48;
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

extern "C" bool fn_02caeba8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02caebec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02caebf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02caec04(void* p) { return false; }

extern "C" bool fn_02caec0c(void* p) { return false; }

extern "C" bool fn_02caec14(void* p) { return true; }

extern "C" bool fn_02caec1c(void* p) { return true; }

extern "C" bool fn_02caec24(void* p) { return false; }

extern "C" bool fn_02caec2c(void* p) { return false; }

extern "C" bool fn_02caec34(void* p) { return true; }

extern "C" void* fn_02caec40(void*, void*) { return 0; }

extern "C" int fn_02caec48(const void*) { return 0; }

extern "C" bool fn_02caec50(void* p) { return true; }

extern "C" void* fn_02caec58(const void*) { return 0; }

extern "C" bool fn_02caec60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02caec74(void*) {}

extern "C" void* fn_02caec78(const void*, unsigned int) { return 0; }

extern "C" bool fn_02caee10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffa8, data_10491048, data_101d3ac8, Pointer,
                            data_1048999c, data_104899a0, data_101d3ab8, Pointer, data_10487130,
                            data_10487158, data_101d3aa8, Token, data_10485ed4, data_10486d3c,
                            data_101d3a98, Token, data_10485ed0, data_10486d38, data_101d3a88);

extern "C" bool fn_02caee18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
