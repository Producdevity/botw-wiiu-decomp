#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/heap_manager.h"

extern "C" bool fn_0332ea4c(void* p) { return false; }

extern "C" bool fn_0332ea54(void* p) { return false; }

extern "C" bool fn_0332ea64(void* p) { return false; }

extern "C" bool fn_0332ea6c(void* p) { return false; }

extern "C" unsigned fn_0332ec50(unsigned value) { return value ? 32 : 0; }

extern "C" void fn_03330488(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0333049c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03330570(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03330644(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03330658(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0333066c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03330740(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03330814(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03330828(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0333083c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03330910(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033309e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033309f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03330a0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03330ae0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03330bb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_03330bc8(void*);

extern "C" void fn_03330f00(void*, int, void*);

extern "C" void* fn_03331148(int id, void* heap) {
    void* object = fn_0308e5a0(0xA4U, heap, 4);

    if (object != 0) {
        object = fn_03330bc8(object);
    }
    fn_03330f00(object, id, heap);
    return object;
}

extern "C" void fn_0333b26c(void* object, unsigned flags);

extern "C" void fn_0333280c(void* object, unsigned flags) {
    teardown::destroy<fn_0333b26c, 0, 0>(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03332860(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" const float data_1046d80c;

extern "C" float fn_03332988(void* p) { return data_1046d80c; }

extern "C" void* fn_03332ac4(void*);

extern "C" void fn_03332e54(void*, int, void*);

extern "C" void* fn_03333194(int id, void* heap) {
    void* object = fn_0308e5a0(0x128U, heap, 4);

    if (object != 0) {
        object = fn_03332ac4(object);
    }
    fn_03332e54(object, id, heap);
    return object;
}

extern "C" void fn_03337194(void* object, unsigned flags) {
    teardown::destroy<fn_0333b26c, 0, 0>(object, flags);
}

extern "C" void* fn_03338368(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_033386b8(void*, void*, void*, void*) {}

extern "C" void fn_033386bc(void*, void*, void*) {}

extern "C" void fn_03337194(void* object, unsigned flags);

extern "C" void fn_03339a64(void* object, unsigned flags) {
    teardown::destroy<fn_03337194, 0, 0>(object, flags);
}

extern "C" void* fn_0333ad08(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10491290, data_10493250, data_102b2f64, Token,
                            data_104868a8, data_1049029c, data_102b2f54, Token, data_104868a4,
                            data_10486b30, data_102b2f34);

extern "C" bool fn_0333afe0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_1046d898;

extern "C" void fn_0333b1e0(int value) { data_1046d898 = value; }

extern "C" void fn_0333b26c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0333b280(void* storage);

extern "C" const unsigned char data_102b308c[];

extern "C" void* data_1046d890;

extern "C" Disposer* data_1046d894;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102b308c;
    }
};
} // namespace

extern "C" void* fn_0333b338(void* heap) {
    if (data_1046d890 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x64, heap, 4));
        data_1046d894 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0333b280(instance);
        }
        data_1046d890 = instance;
    }
    return data_1046d890;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb79c(void*, unsigned);

namespace {
struct MemberDestroyTarget {
    char unknown_0[0x24];
    char member[1];
};
} // namespace

extern "C" void fn_0333b3d8(void* object, int flags) {
    if (object != 0) {
        fn_030bb79c(static_cast<MemberDestroyTarget*>(object)->member, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_1054e00c;

extern "C" float data_1054e010;

extern "C" float data_1054e014;

extern "C" unsigned data_1054e018;

extern "C" const float data_102b3054;

extern "C" const float data_102b3058;

extern "C" void fn_0333b7f8() {
    data_1054e00c = 0;
    data_1054e010 = data_102b3054;
    data_1054e014 = data_102b3058;
    data_1054e018 = 0x8004efu;
}

extern "C" {
extern unsigned char data_1046d898;
}

extern "C" unsigned char fn_0333b874(void) { return data_1046d898; }
