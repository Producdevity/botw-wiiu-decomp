#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10110468[];

extern "C" void* fn_026bd4dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10110468;
    return storage;
}

extern "C" bool fn_026bd550(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026bd55c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026bd568(void*) { return false; }

extern "C" bool fn_026bd570(void*) { return false; }

extern "C" bool fn_026bd578(void* p) { return true; }

extern "C" bool fn_026bd580(void*, void*) { return true; }

extern "C" void fn_026bd588(void*) {}

extern "C" bool fn_026bd58c(void* p) { return false; }

extern "C" bool fn_026bd594(void* p) { return false; }

extern "C" bool fn_026bd59c(void*) { return true; }

extern "C" void fn_026bd5a4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026bd5b4(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026bd5bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026bd5dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026bd5e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5d4, data_1048c5d8, data_10110450, Token,
                            data_10485ed8, data_10486e88, data_10110440, Token, data_10485ed0,
                            data_10486d38, data_10110430);

extern "C" bool fn_026bd5f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026bd6ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_026bd870(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_032c1900(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101106e8;

namespace {
struct Object {
    char padding_28[0x28];
    char member;
};
} // namespace

extern "C" void fn_026beadc(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_032c1900(object);
    registration.second = &data_10263910;
    registration.first = &data_101106e8;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

extern "C" void fn_026c03ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_026c0400(const SafeString* self, const SafeString* other) {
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

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_026c04e8(void* memory, void* payload) {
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

extern "C" bool fn_026c05bc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_026c070c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c0718(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c0724(void* p) { return false; }

extern "C" bool fn_026c072c(void* p) { return false; }

extern "C" bool fn_026c0734(void* p) { return true; }

extern "C" bool fn_026c073c(void* p) { return false; }

extern "C" bool fn_026c0744(void* p) { return true; }

extern "C" int fn_026c08ec(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_026c08f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c0914(void*, const void*) { return false; }

extern "C" void fn_026c091c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
