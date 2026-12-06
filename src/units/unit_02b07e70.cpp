#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_101aa9f8[];

extern "C" const unsigned char data_101aaa08[];

extern "C" const unsigned char data_101aaa20[];

extern "C" void fn_02007998(void* object, unsigned flags);

extern "C" void fn_02b06ec8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_101aa9f8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_101aaa08;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_101aaa20;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_02007998(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" void fn_02b0717c(unsigned int* output) {
    output[528] = 0u;
    output[529] = 0u;
    output[530] = 0u;
}

typedef int s32;

extern "C" int fn_03290df8(void*);

extern "C" void fn_03713120(void*, int, int, int, void*);

extern "C" void* data_10467bfc;

namespace {
struct Manager {
    char unknown_0[0x50];
    void* resource;
};

struct Owner {
    char unknown_0[0x394];
    void* target;
    char unknown_398[0x848 - 0x398];
    s32 used;
    s32 limit;
};
} // namespace

extern "C" void fn_02b075c0(void* owner) {
    void* resource;

    if (data_10467bfc != 0) {
        resource = ((Manager*)data_10467bfc)->resource;
        if ((resource != 0) &&
            (((Owner*)owner)->used + fn_03290df8(resource) < ((Owner*)owner)->limit)) {
            fn_03713120(((Owner*)owner)->target, 0x42, 2, 1, 0);
            return;
        }
    }
    fn_03713120(((Owner*)owner)->target, 0x42, 2, 0, 0);
}

extern "C" bool fn_02b080cc(void* p) { return false; }

extern "C" bool fn_02b080d8(void* p) { return false; }

extern "C" bool fn_02b080e0(void* p) { return false; }

extern "C" bool fn_02b080f0(void* p) { return false; }

extern "C" const float data_101aa46c;

extern "C" float fn_02b0824c(void* p) { return data_101aa46c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cfe4, data_1048cfe8, data_101aa3ec, Pointer,
                            data_10486330, data_10486334, data_101aa3dc, Pointer, data_10485ce0,
                            data_10485ce4, data_101aa3bc, Token, data_10485cd8, data_10485cdc,
                            data_101aa3ac, Token, data_10485cd0, data_10485cd4, data_101aa39c);

extern "C" bool fn_02b08268(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
