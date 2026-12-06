#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037d6a30(void*, int);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink* link);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029a4a30(void* object, unsigned flags) {
    if (object) {
        fn_037d6a30(static_cast<unsigned char*>(object) + 0x70, 2);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x48);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x3c);
        fn_0378c734(reinterpret_cast<ProcLink*>(static_cast<unsigned char*>(object) + 0x34));
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_029a74b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029a74c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029a74dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_029a75b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_029a7684(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029a77f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029a7804(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029a7810(void* p) { return false; }

extern "C" bool fn_029a7818(void* p) { return false; }

extern "C" bool fn_029a7820(void* p) { return true; }

extern "C" bool fn_029a7828(void* p) { return false; }

extern "C" bool fn_029a7830(void* p) { return false; }

extern "C" bool fn_029a7838(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029a799c(const void* object) {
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

extern "C" void* fn_029a79a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029a79c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029a79cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e3bc, data_1048e3b8, data_1017798c, Token,
                            data_10485ed8, data_10486e88, data_10177914, Token, data_10485ed0,
                            data_10486d38, data_10177904);

extern "C" bool fn_029a79d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
