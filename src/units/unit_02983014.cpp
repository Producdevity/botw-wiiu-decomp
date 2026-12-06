#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02a279dc(void* manager, void* owner);

extern "C" int fn_02a27ac4(void* manager, void* owner);

extern "C" void* data_1046378c;

namespace {
struct Object {
    void* owner;
    char unknown_4[0x318 - 4];
    unsigned char flag;
};
} // namespace

extern "C" void fn_02982d80(void* object) {
    if (((Object*)object)->flag != 0) {
        void* manager = (char*)data_1046378c + 0x5C0;
        if (manager != 0 && fn_02a27ac4(manager, ((Object*)object)->owner) != 0) {
            fn_02a279dc(manager, ((Object*)object)->owner);
        }
    }
}

extern "C" void fn_029832bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029832d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029832e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_029833b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0298348c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02983600(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0298360c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02983618(void* p) { return false; }

extern "C" bool fn_02983620(void* p) { return false; }

extern "C" bool fn_02983628(void* p) { return true; }

extern "C" bool fn_02983630(void* p) { return false; }

extern "C" bool fn_02983638(void* p) { return false; }

extern "C" bool fn_02983640(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029837a4(const void* object) {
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

extern "C" void* fn_029837ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029837cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029837d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e2f0, data_1048e2f4, data_10173cc0, Token,
                            data_10485ed8, data_10486e88, data_10173c48, Token, data_10485ed0,
                            data_10486d38, data_10173c38);

extern "C" bool fn_029837e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
