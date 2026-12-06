#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025554c8(void* p) { return false; }

extern "C" void fn_025554d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_031968e4(void*);

extern "C" void* fn_031979fc(void*, void*, void*, void*, void*, void*);

namespace {
struct Owner {
    char unknown_0[0xE8];
    char* vtable;
};
struct Target {
    char unknown_0[0x88];
    unsigned char state;
};
} // namespace

extern "C" void fn_02555988(void** self, int enable) {
    Owner* owner = (Owner*)*self;
    Target* target = (Target*)(*(void* (**)(void*))(owner->vtable + 0x30c))(owner);
    if (target != 0) {
        unsigned char state = target->state;
        if (enable != 0) {
            if (state != 2)
                fn_031979fc(target, 0, (void*)2, 0, (void*)1, 0);
        } else if (state == 2) {
            fn_031968e4(target);
        }
    }
}

extern "C" unsigned char data_100ddd88[];

extern "C" unsigned char data_100ddd70[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0255639c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ddd88;
        fn_030ea0cc(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ddd70;
    }
    fn_030ea284(self, (char*)self + 36, &key);
}

extern "C" void fn_025570f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02557108(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0255711c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02557128(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02557134(void* p) { return false; }

extern "C" bool fn_0255713c(void* p) { return false; }

extern "C" bool fn_02557144(void* p) { return true; }

extern "C" bool fn_0255714c(void* p) { return false; }

extern "C" bool fn_02557154(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0255716c(const void* object) {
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

extern "C" void* fn_02557174(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02557194(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255719c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_025572e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_025573b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_02557640(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8e4, data_1048b8e0, data_100dda9c, Token,
                            data_10485ed8, data_10486e88, data_100dda24, Token, data_10485ed0,
                            data_10486d38, data_100dda14);

extern "C" bool fn_02557648(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
