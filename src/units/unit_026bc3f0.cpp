#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026bc618(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_026bc62c(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" bool fn_026bc648(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_026bc77c(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_026bc7cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_026bc810(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_026bc9d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026bc9dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026bc9e8(void* p) { return false; }

extern "C" bool fn_026bc9f0(void* p) { return false; }

extern "C" bool fn_026bc9f8(void* p) { return true; }

extern "C" bool fn_026bca00(void* p) { return false; }

extern "C" bool fn_026bca08(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026bcd40(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026bcd48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026bcd68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026bcd70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5ac, data_1048c5c8, data_1010fce4, Token,
                            data_10485ed8, data_10486e88, data_1010fcd4, Token, data_10485ed0,
                            data_10486d38, data_1010fcc4);

extern "C" bool fn_026bcd7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
