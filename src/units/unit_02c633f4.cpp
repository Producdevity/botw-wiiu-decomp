#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c62160(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c621b4(const unsigned char*) { return true; }

extern "C" int data_101c8968;

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02c621bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101c8968;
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

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02c62258(void*);

struct InferredObject;

extern "C" unsigned int fn_02d82148(const void*);

extern "C" u8 fn_02c623bc(struct InferredObject** object_slot) {
    s32 result = 0;
    if ((fn_02d82148(*object_slot) != 0) && (fn_02c62258(object_slot) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_02c6361c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c63660(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02c6366c(void* p) { return false; }

extern "C" bool fn_02c63674(void* p) { return false; }

extern "C" bool fn_02c6367c(void* p) { return true; }

extern "C" bool fn_02c63684(void* p) { return true; }

extern "C" bool fn_02c6368c(void* p) { return false; }

extern "C" bool fn_02c63694(void* p) { return false; }

extern "C" bool fn_02c6369c(void* p) { return true; }

extern "C" void* fn_02c636a8(void*, void*) { return 0; }

extern "C" int fn_02c636b0(const void*) { return 0; }

extern "C" bool fn_02c636b8(void* p) { return true; }

extern "C" void* fn_02c636c0(const void*) { return 0; }

extern "C" bool fn_02c636c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c636dc(void*) {}

extern "C" void* fn_02c636e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c63878(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe54, data_10490ec8, data_101c8878, Pointer,
                            data_1048999c, data_104899a0, data_101c8868, Pointer, data_10487130,
                            data_10487158, data_101c8838, Token, data_10485ed4, data_10486d3c,
                            data_101c8828, Token, data_10485ed0, data_10486d38, data_101c8818);

extern "C" bool fn_02c63880(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
