#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" bool fn_02195c14(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_1003b7a0[];

extern "C" void* fn_02195c1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003b7a0;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_022f89fc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_1003b790;

extern "C" s32 data_1003b794;

extern "C" void fn_02195c80(void* object, void* context) {
    fn_022f89fc(object, context);
    fn_037946f0(object, (s32)&data_1003b794, 1, 0, 0, data_1003b790);
}

extern "C" bool fn_02195cd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02195cdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02195ce8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02195cf4(void*) { return false; }

extern "C" bool fn_02195cfc(void*) { return false; }

extern "C" bool fn_02195d04(void* p) { return true; }

extern "C" bool fn_02195d0c(void*, void*) { return true; }

extern "C" bool fn_02195d14(void* p) { return false; }

extern "C" bool fn_02195d1c(void* p) { return false; }

extern "C" bool fn_02195d24(void*) { return true; }

extern "C" void fn_02195d2c(void*) {}

extern "C" void* fn_02195d30(void*, void*) { return 0; }

extern "C" int fn_02195d38(const void*) { return 0; }

extern "C" bool fn_02195d40(void*, void*, void*) { return true; }

extern "C" void* fn_02195d48(const void*) { return 0; }

extern "C" bool fn_02195d50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02195d64(void*) {}

extern "C" void* fn_02195d68(const void*, unsigned int) { return 0; }

extern "C" bool fn_02195d70(void*, const void*) { return true; }

extern "C" const float data_1003b79c;

extern "C" float fn_02195d78(void* p) { return data_1003b79c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048828c, data_10488290, data_1003b780, Pointer,
                            data_10487160, data_1048715c, data_1003b770, Pointer, data_10487130,
                            data_10487158, data_1003b760, Token, data_10485ed4, data_10486d3c,
                            data_1003b750, Token, data_10485ed0, data_10486d38, data_1003b740);

extern "C" bool fn_02195d84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02195ec4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02196e28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02196e6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02196e78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02196e84(void* p) { return false; }

extern "C" bool fn_02196e8c(void* p) { return false; }

extern "C" bool fn_02196e94(void* p) { return true; }

extern "C" bool fn_02196e9c(void* p) { return true; }

extern "C" bool fn_02196ea4(void* p) { return false; }

extern "C" bool fn_02196eac(void* p) { return false; }

extern "C" bool fn_02196eb4(void* p) { return true; }

extern "C" void* fn_02196ec0(void*, void*) { return 0; }

extern "C" int fn_02196ec8(const void*) { return 0; }

extern "C" bool fn_02196ed0(void* p) { return true; }

extern "C" void* fn_02196ed8(const void*) { return 0; }

extern "C" bool fn_02196ee0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02196ef4(void*) {}

extern "C" void* fn_02196ef8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02197090(void*, const void*) { return true; }
