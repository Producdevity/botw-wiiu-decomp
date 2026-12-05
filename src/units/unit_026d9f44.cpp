#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d8d78(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026d8db4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011506c[];

extern "C" void* fn_026d8df0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1011506c;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d8e60(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026d8eb4(void*, void*) { return true; }

extern "C" unsigned char data_1011503c[];

extern "C" unsigned char data_10115050[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_026d9ed0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011503c;
        fn_030e9ff4(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10115050;
    }
    fn_030e9ff4(self, (char*)self + 36, &key);
}

extern "C" void* fn_026d9f98(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" bool fn_026d9fb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d9fc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d9fcc(void*) { return false; }

extern "C" bool fn_026d9fd4(void*) { return false; }

extern "C" bool fn_026d9fdc(void* p) { return true; }

extern "C" bool fn_026d9fe4(void* p) { return false; }

extern "C" bool fn_026d9fec(void* p) { return false; }

extern "C" bool fn_026d9ff4(void*) { return true; }

extern "C" void fn_026d9ffc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026da00c(const void* object) {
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

extern "C" void* fn_026da014(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026da034(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026da03c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_026da048(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_026da130(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_026da204(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c738, data_1048c73c, data_10114eec, Token,
                            data_10485ed8, data_10486e88, data_10114edc, Token, data_10485ed0,
                            data_10486d38, data_10114ecc);

extern "C" bool fn_026da218(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
