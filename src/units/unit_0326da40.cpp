#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0326d1a0(void* storage) {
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

extern "C" unsigned char data_1029bca0[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0326d28c(void*);

extern "C" void fn_0326d2ec(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1029bca0;
            (*(const void**)((char*)object + 12)) = table;
        }
        if ((*(int*)((char*)object + 32)) & 1) {
            fn_0326d28c(object);
        }
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct Object {
    char unknown_0[0x20];
    int flags;
};

struct Singleton {
    char unknown_0[0x1C];
    int state;
};
} // namespace

extern "C" void fn_03417cc4(int);

extern "C" Singleton* data_1047aff0;

extern "C" void fn_0326d378(void* object) {
    if ((data_1047aff0 == 0) || (data_1047aff0->state != 1)) {
        fn_03417cc4(0);
        ((Object*)object)->flags |= 1;
    }
}

extern "C" bool fn_0326e158(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0326e19c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0326e1e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326e1ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326e1f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326e204(void* p) { return false; }

extern "C" bool fn_0326e20c(void* p) { return false; }

extern "C" bool fn_0326e214(void* p) { return true; }

extern "C" bool fn_0326e21c(void* p) { return false; }

extern "C" bool fn_0326e224(void* p) { return false; }

extern "C" bool fn_0326e22c(void* p) { return true; }

extern "C" void* fn_0326e238(void*, void*) { return 0; }

extern "C" int fn_0326e240(const void*) { return 0; }

extern "C" bool fn_0326e248(void* p) { return true; }

extern "C" void* fn_0326e250(const void*) { return 0; }

extern "C" bool fn_0326e258(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326e26c(void*) {}

extern "C" void* fn_0326e270(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326e598(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490138, data_10492938, data_1029ba7c, Token,
                            data_10485ed4, data_10486d3c, data_1029ba6c, Token, data_10485ed0,
                            data_10486d38, data_1029ba5c);

extern "C" bool fn_0326e5a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
