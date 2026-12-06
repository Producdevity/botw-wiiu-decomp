#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02899bf0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10151cf8[];

extern "C" unsigned char data_10151ce8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02899f6c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151cf8;
        fn_030e9aa8(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151ce8;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104ec548;

extern "C" float data_104ec54c;

extern "C" float data_104ec550;

extern "C" unsigned data_104ec554;

extern "C" const float data_10151d08;

extern "C" const float data_10151d0c;

extern "C" void fn_02899fe0() {
    data_104ec548 = 0;
    data_104ec54c = data_10151d08;
    data_104ec550 = data_10151d0c;
    data_104ec554 = 0x8004efu;
}

extern "C" bool fn_0289a020(void* p) { return false; }

extern "C" bool fn_0289a028(void* p) { return false; }

extern "C" bool fn_0289a030(void* p) { return true; }

extern "C" bool fn_0289a038(void* p) { return true; }

extern "C" bool fn_0289a040(void* p) { return false; }

extern "C" bool fn_0289a048(void* p) { return false; }

extern "C" bool fn_0289a050(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0289a068(const void* object) {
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

extern "C" void* fn_0289a070(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0289a090(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289a098(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da00, data_1048da04, data_10151cd0, Token,
                            data_10485ed8, data_10486e88, data_10151cc0, Token, data_10485ed0,
                            data_10486d38, data_10151cb0);

extern "C" bool fn_0289a0a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
