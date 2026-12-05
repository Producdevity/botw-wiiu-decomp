#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0210187c(void* object, unsigned flags);

extern "C" void fn_02103b74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0210187c, 0, 0>(object, release_flags);
}

typedef float f32;

extern "C" void fn_02102d60(void*);

extern "C" void fn_0210340c(void*, float);

struct StatefulEntry;

extern "C" StatefulEntry* fn_0378af4c(void*);

extern "C" void fn_0378b19c(void*, void*);

extern "C" f32 data_10021724;

extern "C" void fn_02103f08(void** owner) {
    void* entry;

    fn_02102d60(owner);
    fn_0210340c(owner, data_10021724);
    entry = *owner;
    if (fn_0378af4c(entry) != 0) {
        fn_0378b19c(entry, 0);
    }
}

extern "C" bool fn_02104578(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021045bc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_02104600(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210460c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02104618(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02104624(void* p) { return false; }

extern "C" bool fn_0210462c(void* p) { return false; }

extern "C" bool fn_02104634(void* p) { return true; }

extern "C" bool fn_0210463c(void* p) { return false; }

extern "C" bool fn_02104644(void* p) { return false; }

extern "C" bool fn_0210464c(void* p) { return true; }

extern "C" void* fn_02104658(void*, void*) { return 0; }

extern "C" int fn_02104660(const void*) { return 0; }

extern "C" bool fn_02104668(void* p) { return true; }

extern "C" void* fn_02104670(const void*) { return 0; }

extern "C" bool fn_02104678(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210468c(void*) {}

extern "C" void* fn_02104690(const void*, unsigned int) { return 0; }

extern "C" bool fn_02104b68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487868, data_10487864, data_100216e8, Pointer,
                            data_1048784c, data_10487850, data_100216d8, Pointer, data_10485ed4,
                            data_10486d3c, data_100216b8, Pointer, data_10485ed0, data_10486d38,
                            data_100216a8);

extern "C" bool fn_02104b70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
