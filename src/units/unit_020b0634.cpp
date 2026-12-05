#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_100143ac[];

extern "C" const unsigned char data_100143bc[];

extern "C" const unsigned char data_100143d4[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_020aef48(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_100143ac;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_100143bc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_100143d4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_020aefc0(void* p) { return true; }

extern "C" bool fn_020aefc8(void* p) { return true; }

extern "C" bool fn_020af00c(void* p) { return false; }

extern "C" const float data_10013f08;

extern "C" float fn_020af050(void* p) { return data_10013f08; }

extern "C" bool fn_020af05c(void* p) { return false; }

extern "C" bool fn_020af064(void* p) { return false; }

extern "C" bool fn_020af074(void* p) { return false; }

extern "C" bool fn_020af07c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487240, data_10487244, data_10013ef0, Token,
                            data_10485cd8, data_10485cdc, data_10013ee0, Token, data_10485cd0,
                            data_10485cd4, data_10013ed0);

extern "C" bool fn_020af204(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

typedef int s32;

extern "C" int fn_0331dafc(void*);

extern "C" int fn_03799e00(void*);

namespace {
struct Entity {
    unsigned char padding_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" s32 fn_020af61c(void* object) {
    s32 target;
    s32 component;
    Entity* entity = (Entity*)object;

    if (fn_03799e00(entity) != 0 ||
        ((target = ((s32 (*)(void*))entity->vtable[263])(entity), target != 0) &&
         (component = fn_0331dafc((void*)(target + 0x100)), component != 0) &&
         ((s32 (*)())((Entity*)component)->vtable[101])() != 0)) {
        return 1;
    }
    return 0;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020b085c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_020b0a14(void* p) { return true; }

extern "C" bool fn_020b0a5c(void* p) { return false; }

extern "C" const float data_10014458;

extern "C" float fn_020b0aa0(void* p) { return data_10014458; }

extern "C" bool fn_020b0aac(void* p) { return false; }

extern "C" bool fn_020b0ab4(void* p) { return false; }

extern "C" bool fn_020b0ac4(void* p) { return false; }
