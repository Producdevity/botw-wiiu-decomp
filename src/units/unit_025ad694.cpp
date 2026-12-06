#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025accc0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_025ace94(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x44);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x28);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025acef8(void* p) { return true; }

extern "C" unsigned char data_100eb018[];

extern "C" unsigned char data_100eb020[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_025ad620(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100eb018;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100eb020;
    }
    fn_030ea284(self, (char*)self + 36, &key);
}

extern "C" bool fn_025ad7e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ad7ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ad7f8(void* p) { return false; }

extern "C" bool fn_025ad800(void* p) { return false; }

extern "C" bool fn_025ad808(void* p) { return true; }

extern "C" bool fn_025ad810(void* p) { return false; }

extern "C" bool fn_025ad818(void* p) { return false; }

extern "C" bool fn_025ad820(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025ad838(const void* object) {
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

extern "C" void* fn_025ad840(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ad860(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ad868(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcd0, data_1048bcd4, data_100eaf54, Token,
                            data_10485ed8, data_10486e88, data_100eaf44, Token, data_10485ed0,
                            data_10486d38, data_100eaf34);

extern "C" bool fn_025ad874(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
