#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027f9960(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101395fc[];

extern "C" void* fn_027f9968(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101395fc;
    *(unsigned char*)((char*)storage + 32) = 1;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027f99d4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027f9a28(void*, void*) { return true; }

namespace {
struct Vtable {
    char padding_0[0x2BC];
    int* (*getSlot)(void*);
};

struct Target {
    char padding_0[0xE8];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_101394d0;

extern "C" void fn_027f9a70(void** object) {
    Target* target = (Target*)*object;
    int* slot = target->vtable->getSlot(target);
    if (slot != 0) {
        *slot = 0;
    }
    fn_037b8284(object, &data_101394d0, 0);
}

namespace {
struct ClassInfo {
    char padding_0[0x2BC];
    int* (*get_slot)(void*);
};
struct Owner {
    char padding_0[0xE8];
    ClassInfo* info;
};
} // namespace

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_101394d8;

extern "C" void fn_027f9b40(void** object) {
    Owner* owner = (Owner*)*object;
    int* slot = owner->info->get_slot(owner);
    if (slot != 0) {
        *slot = 0;
    }
    fn_037b8284(object, &data_101394d8, 0);
}

extern "C" void fn_027f9fd8(void*) {}

extern "C" bool fn_027fa928(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_027fa934(void*) { return false; }

extern "C" bool fn_027fa93c(void*) { return false; }

extern "C" bool fn_027fa944(void* p) { return true; }

extern "C" bool fn_027fa94c(void* p) { return false; }

extern "C" bool fn_027fa954(void* p) { return false; }

extern "C" bool fn_027fa95c(void*) { return true; }

extern "C" void fn_027fa964(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027fa974(const void* object) {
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

extern "C" void* fn_027fa97c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027fa99c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027fa9a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027faa98(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_027fab6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d0c8, data_1048d0cc, data_10139418, Token,
                            data_10485ed8, data_10486e88, data_10139408, Token, data_10485ed0,
                            data_10486d38, data_101393f8);

extern "C" bool fn_027fab80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
