#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230afec(void*, const void*);

extern "C" unsigned char data_10020d68[];

extern "C" void* fn_020ff454(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    fn_0230afec(storage, arg);
    *(const void**)((char*)storage + 12) = data_10020d68;
    return storage;
}

extern "C" void fn_0230b0cc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_10020d58;

extern "C" int data_10020d5c;

extern "C" void fn_020ff4b8(void* object, void* other) {
    float scale = data_10020d58;
    fn_037946f0(object, (int)(&data_10020d5c), 1, 0, 0, scale);
    fn_0230b0cc(object, other);
}

extern "C" bool fn_020ff518(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ff524(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ff530(void*) { return false; }

extern "C" bool fn_020ff538(void*) { return false; }

extern "C" bool fn_020ff540(void* p) { return true; }

extern "C" bool fn_020ff548(void* p) { return false; }

extern "C" bool fn_020ff550(void* p) { return false; }

extern "C" bool fn_020ff558(void*) { return true; }

extern "C" void fn_020ff560(void*) {}

extern "C" void* fn_020ff564(void*, void*) { return 0; }

extern "C" int fn_020ff56c(const void*) { return 0; }

extern "C" bool fn_020ff574(void*, void*, void*) { return true; }

extern "C" void* fn_020ff57c(const void*) { return 0; }

extern "C" bool fn_020ff584(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ff598(void*) {}

extern "C" void* fn_020ff59c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ff5a4(void*, const void*) { return true; }

extern "C" bool fn_020ff5ac(const unsigned char*) { return true; }

extern "C" void fn_0230b068(void* object, unsigned flags);

extern "C" void fn_020ff734(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0230b068, 0, 0>(object, release_flags);
}

extern "C" bool fn_021005a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021005e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021005f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02100600(void* p) { return false; }

extern "C" bool fn_02100608(void* p) { return false; }

extern "C" bool fn_02100610(void* p) { return true; }

extern "C" bool fn_02100618(void* p) { return true; }

extern "C" bool fn_02100620(void* p) { return false; }

extern "C" bool fn_02100628(void* p) { return false; }

extern "C" bool fn_02100630(void* p) { return true; }

extern "C" void* fn_0210063c(void*, void*) { return 0; }

extern "C" int fn_02100644(const void*) { return 0; }

extern "C" bool fn_0210064c(void* p) { return true; }

extern "C" void* fn_02100654(const void*) { return 0; }

extern "C" bool fn_0210065c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02100670(void*) {}

extern "C" void* fn_02100674(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210080c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487578, data_1048757c, data_10020ea8, Pointer,
                            data_10487130, data_10487158, data_10020e98, Pointer, data_10485ed4,
                            data_10486d3c, data_10020e88, Pointer, data_10485ed0, data_10486d38,
                            data_10020e78);

extern "C" bool fn_02100814(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
