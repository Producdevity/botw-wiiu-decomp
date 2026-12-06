#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"

extern "C" int data_10023eb8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0210f404(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0210f0c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(172);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0210f404(storage, a);
    *(const void**)((char*)storage + 12) = &data_10023eb8;
    void* member = (char*)storage + 164;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_0210f534(void* object, unsigned flags);

extern "C" void fn_0210f154(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0210f534, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0210ff3c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10023eb0;

namespace {
struct MemberPairBinder {
    char unknown_0[0xA4];
    char member_a4[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0210f214(void* object) {
    Pair pair;

    fn_0210ff3c(object);
    pair.second = &data_10263910;
    pair.first = &data_10023eb0;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_a4, &pair.first);
}

extern "C" bool fn_0210f268(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210f274(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210f280(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210f28c(void* p) { return false; }

extern "C" bool fn_0210f294(void* p) { return false; }

extern "C" bool fn_0210f29c(void* p) { return true; }

extern "C" bool fn_0210f2a4(void* p) { return false; }

extern "C" bool fn_0210f2ac(void* p) { return false; }

extern "C" bool fn_0210f2b4(void* p) { return true; }

extern "C" void* fn_0210f2c0(void*, void*) { return 0; }

extern "C" int fn_0210f2c8(const void*) { return 0; }

extern "C" bool fn_0210f2d0(void* p) { return true; }

extern "C" void* fn_0210f2d8(const void*) { return 0; }

extern "C" bool fn_0210f2e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210f2f4(void*) {}

extern "C" void* fn_0210f2f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210f300(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487944, data_10487948, data_10023e9c, Pointer,
                            data_1048793c, data_10487940, data_10023e8c, Pointer, data_10485ed4,
                            data_10486d3c, data_10023e7c, Pointer, data_10485ed0, data_10486d38,
                            data_10023e6c);

extern "C" bool fn_0210f308(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x9C, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0210f534(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0210f594(void* p) { return true; }

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" int fn_02b61950(void*, void*);

extern "C" void fn_0210fee4(void** object) {
    void* context = *object;
    fn_02b616f0((char*)object + 0x9C, context);
    fn_02b616bc((char*)object + 0x9C, (void*)fn_02b61950((char*)object + 0x9C, context));
}

extern "C" bool fn_021101d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02110218(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02110224(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02110230(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211023c(void* p) { return false; }

extern "C" bool fn_02110244(void* p) { return false; }

extern "C" bool fn_0211024c(void* p) { return true; }

extern "C" bool fn_02110254(void* p) { return false; }

extern "C" bool fn_0211025c(void* p) { return false; }

extern "C" bool fn_02110264(void* p) { return true; }

extern "C" void* fn_02110270(void*, void*) { return 0; }

extern "C" int fn_02110278(const void*) { return 0; }

extern "C" bool fn_02110280(void* p) { return true; }

extern "C" void* fn_02110288(const void*) { return 0; }

extern "C" bool fn_02110290(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021102a4(void*) {}

extern "C" void* fn_021102a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02110440(void*, const void*) { return true; }
