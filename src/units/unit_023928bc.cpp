#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_1009729c[];

extern "C" void* fn_02391c04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009729c;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_022f89fc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10097290;

extern "C" s32 data_10097294;

extern "C" void fn_02391c68(void* object, void* value) {
    fn_022f89fc(object, value);
    fn_037946f0(object, (s32)&data_10097294, 1, 0, 0, data_10097290);
}

extern "C" bool fn_02391cb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02391cc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02391cd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02391cdc(void*) { return false; }

extern "C" bool fn_02391ce4(void*) { return false; }

extern "C" bool fn_02391cec(void* p) { return true; }

extern "C" bool fn_02391cf4(void*, void*) { return true; }

extern "C" bool fn_02391cfc(void* p) { return false; }

extern "C" bool fn_02391d04(void* p) { return false; }

extern "C" bool fn_02391d0c(void*) { return true; }

extern "C" void fn_02391d14(void*) {}

extern "C" void* fn_02391d18(void*, void*) { return 0; }

extern "C" int fn_02391d20(const void*) { return 0; }

extern "C" bool fn_02391d28(void*, void*, void*) { return true; }

extern "C" void* fn_02391d30(const void*) { return 0; }

extern "C" bool fn_02391d38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02391d4c(void*) {}

extern "C" void* fn_02391d50(const void*, unsigned int) { return 0; }

extern "C" bool fn_02391d58(void*, const void*) { return true; }

extern "C" const float data_10097298;

extern "C" float fn_02391d60(void* p) { return data_10097298; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a3a8, data_1048a3ac, data_10097280, Pointer,
                            data_10487160, data_1048715c, data_10097270, Pointer, data_10487130,
                            data_10487158, data_10097260, Token, data_10485ed4, data_10486d3c,
                            data_10097250, Token, data_10485ed0, data_10486d38, data_10097240);

extern "C" bool fn_02391d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02391eac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02392034(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02392088(void* p) { return true; }

extern "C" bool fn_02392ae4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02392af0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02392afc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02392b08(void* p) { return false; }

extern "C" bool fn_02392b10(void* p) { return false; }

extern "C" bool fn_02392b18(void* p) { return true; }

extern "C" bool fn_02392b20(void* p) { return false; }

extern "C" bool fn_02392b28(void* p) { return false; }

extern "C" bool fn_02392b30(void* p) { return true; }

extern "C" void* fn_02392b3c(void*, void*) { return 0; }

extern "C" int fn_02392b44(const void*) { return 0; }

extern "C" bool fn_02392b4c(void* p) { return true; }

extern "C" void* fn_02392b54(const void*) { return 0; }

extern "C" bool fn_02392b5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02392b70(void*) {}

extern "C" void* fn_02392b74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02392b7c(void*, const void*) { return true; }
