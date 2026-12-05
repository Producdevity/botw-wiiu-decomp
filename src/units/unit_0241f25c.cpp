#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0241e4fc(void*, const void*);

extern "C" unsigned char data_100afe38[];

extern "C" void* fn_0241e234(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_0241e4fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100afe38;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_0241e5c0(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100afe24;

extern "C" s32 data_100afe28;

extern "C" void fn_0241e29c(void* object) {
    fn_0241e5c0(object);
    fn_037946f0(object, (s32)&data_100afe28, 0, 0, 0, data_100afe24);
}

extern "C" bool fn_0241e2f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241e304(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241e310(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241e31c(void*) { return false; }

extern "C" bool fn_0241e324(void*) { return false; }

extern "C" bool fn_0241e32c(void* p) { return true; }

extern "C" bool fn_0241e334(void* p) { return false; }

extern "C" bool fn_0241e33c(void* p) { return false; }

extern "C" bool fn_0241e344(void*) { return true; }

extern "C" void fn_0241e34c(void*) {}

extern "C" void* fn_0241e350(void*, void*) { return 0; }

extern "C" int fn_0241e358(const void*) { return 0; }

extern "C" bool fn_0241e360(void*, void*, void*) { return true; }

extern "C" void* fn_0241e368(const void*) { return 0; }

extern "C" bool fn_0241e370(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241e384(void*) {}

extern "C" void* fn_0241e388(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241e390(void*, const void*) { return true; }

extern "C" float fn_0241e398(void* p) { return *(float*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aba4, data_1048aba8, data_100afe14, Pointer,
                            data_104892e0, data_104892e4, data_100afe04, Pointer, data_10485ed4,
                            data_10486d3c, data_100afdf4, Pointer, data_10485ed0, data_10486d38,
                            data_100afde4);

extern "C" bool fn_0241e3a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241e4a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0241e5b8(void* p) { return true; }

extern "C" void fn_0241ef84() {}

extern "C" bool fn_0241f2b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0241f2f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0241f338(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241f344(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241f350(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241f35c(void* p) { return false; }

extern "C" bool fn_0241f364(void* p) { return false; }

extern "C" bool fn_0241f36c(void* p) { return true; }

extern "C" bool fn_0241f374(void* p) { return false; }

extern "C" bool fn_0241f37c(void* p) { return false; }

extern "C" bool fn_0241f384(void* p) { return true; }

extern "C" void* fn_0241f390(void*, void*) { return 0; }

extern "C" int fn_0241f398(const void*) { return 0; }

extern "C" bool fn_0241f3a0(void* p) { return true; }

extern "C" void* fn_0241f3a8(const void*) { return 0; }

extern "C" bool fn_0241f3b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241f3c4(void*) {}

extern "C" void* fn_0241f3c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241f6f0(void*, const void*) { return true; }
