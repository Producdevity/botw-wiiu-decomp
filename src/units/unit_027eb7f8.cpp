#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027eb56c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027eb5c0(void* p) { return true; }

extern "C" unsigned char data_10137a50[];

extern "C" unsigned char data_10137a54[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_027eb784(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10137a50;
        fn_030e9aa8(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10137a54;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104e63a0;

extern "C" float data_104e63a4;

extern "C" float data_104e63a8;

extern "C" unsigned data_104e63ac;

extern "C" const float data_10137a58;

extern "C" const float data_10137a5c;

extern "C" void fn_027eb7f8() {
    data_104e63a0 = 0;
    data_104e63a4 = data_10137a58;
    data_104e63a8 = data_10137a5c;
    data_104e63ac = 0x8004efu;
}

extern "C" bool fn_027eb838(void* p) { return false; }

extern "C" bool fn_027eb840(void* p) { return false; }

extern "C" bool fn_027eb848(void* p) { return true; }

extern "C" bool fn_027eb850(void* p) { return false; }

extern "C" bool fn_027eb858(void* p) { return false; }

extern "C" bool fn_027eb860(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027eb878(const void* object) {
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

extern "C" void* fn_027eb880(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027eb8a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027eb8a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d068, data_1048d06c, data_10137a2c, Token,
                            data_10485ed8, data_10486e88, data_10137a1c, Token, data_10485ed0,
                            data_10486d38, data_10137a0c);

extern "C" bool fn_027eb8b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
