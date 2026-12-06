#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0355b1a4() {}

extern "C" const unsigned char data_102e28a8[];

extern "C" const unsigned char data_102e28b8[];

extern "C" const unsigned char data_102e28d0[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_0355b2d0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102e28a8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102e28b8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102e28d0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

namespace {
struct Target {
    char unknown_0[0x90];
    int flags;
};
struct Owner {
    char unknown_0[0x398];
    Target* target;
    char unknown_39c[0x544 - 0x39C];
    signed char state;
    unsigned char enabled;
};
} // namespace

extern "C" void fn_0355b530(void* object, signed char value) {
    Target* target = ((Owner*)object)->target;
    if (target != 0) {
        if ((value == 0) && (((Owner*)object)->enabled != 0)) {
            target->flags |= 0x200;
            ((Owner*)object)->state = value;
            return;
        }
        target->flags &= ~0x200;
        ((Owner*)object)->state = value;
        return;
    }
    ((Owner*)object)->state = value;
}

extern "C" void fn_0355b5f0(void*) {}

extern "C" bool fn_0355b674(void* p) { return true; }

extern "C" bool fn_0355b67c(void* p) { return true; }

extern "C" bool fn_0355b6c0(void* p) { return false; }

extern "C" const float data_102e23e0;

extern "C" float fn_0355b704(void* p) { return data_102e23e0; }

extern "C" bool fn_0355b710(void* p) { return false; }

extern "C" bool fn_0355b718(void* p) { return false; }

extern "C" bool fn_0355b728(void* p) { return false; }

extern "C" bool fn_0355b730(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10493fe0, data_10493fe4, data_102e23d0, Token,
                            data_10485cd8, data_10485cdc, data_102e23c0, Token, data_10485cd0,
                            data_10485cd4, data_102e23b0);

extern "C" bool fn_0355b8b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
