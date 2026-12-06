#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0280f6a4(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x4c);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0280f700(void* p) { return true; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1013c2ec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0280f878(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013c2ec;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e7504;

extern "C" float data_104e7508;

extern "C" float data_104e750c;

extern "C" unsigned data_104e7510;

extern "C" const float data_1013c304;

extern "C" const float data_1013c308;

extern "C" void fn_0280f8b8() {
    data_104e7504 = 0;
    data_104e7508 = data_1013c304;
    data_104e750c = data_1013c308;
    data_104e7510 = 0x8004efu;
}

extern "C" bool fn_0280f8f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280f904(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280f910(void* p) { return false; }

extern "C" bool fn_0280f918(void* p) { return false; }

extern "C" bool fn_0280f920(void* p) { return true; }

extern "C" bool fn_0280f928(void* p) { return false; }

extern "C" bool fn_0280f930(void* p) { return false; }

extern "C" bool fn_0280f938(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0280f950(const void* object) {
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

extern "C" void* fn_0280f958(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280f978(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280f980(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0280f98c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d2e8, data_1048d2ec, data_1013c29c, Token,
                            data_10485ed8, data_10486e88, data_1013c28c, Token, data_10485ed0,
                            data_10486d38, data_1013c27c);

extern "C" bool fn_0280f994(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
