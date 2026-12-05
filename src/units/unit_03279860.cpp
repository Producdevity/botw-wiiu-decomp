#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_03277508(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0327755c(void* p) { return true; }

extern "C" unsigned char data_1029dd70[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03277568(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1029dd70;
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 33) = 0;
    *(unsigned*)((char*)storage + 36) = -1;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    return storage;
}

struct Opaque_03799d7c;

extern "C" int fn_03277778(void* self);

extern "C" void* fn_03799d7c(Opaque_03799d7c* owner, unsigned int key);

extern "C" void fn_03195b04(void* target);

extern "C" void fn_0315c31c(void* object, int flag, int value);

extern "C" void fn_03197e04(void* target, int enable);

struct Opaque_03277840_Owner {
    unsigned char unknown_000[912];
    void* object_390;
};

struct Opaque_03277840 {
    Opaque_03277840_Owner* owner;
};

extern "C" void fn_03277840(Opaque_03277840* self) {
    if (fn_03277778(self) != 0)
        return;
    void* target = fn_03799d7c(reinterpret_cast<Opaque_03799d7c*>(self->owner), 0);
    if (target == 0)
        return;
    fn_03195b04(target);
    fn_0315c31c(self->owner->object_390, 1, 0);
    fn_03197e04(target, 1);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0327a060(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0327a134(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0327a148(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0327a2bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327a2c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327a2d4(void*) { return false; }

extern "C" bool fn_0327a2dc(void*) { return false; }

extern "C" bool fn_0327a2e4(void* p) { return true; }

extern "C" bool fn_0327a2ec(void*, void*) { return true; }

extern "C" bool fn_0327a2f8(void* p) { return false; }

extern "C" bool fn_0327a300(void* p) { return false; }

extern "C" bool fn_0327a308(void*) { return true; }

extern "C" void fn_0327a310(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0327a46c(const void* object) {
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

extern "C" void* fn_0327a474(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0327a494(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0327a49c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490254, data_10492964, data_1029da10, Token,
                            data_10485ed8, data_10486e88, data_1029d998, Token, data_10485ed0,
                            data_10486d38, data_1029d988);

extern "C" bool fn_0327a4a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
