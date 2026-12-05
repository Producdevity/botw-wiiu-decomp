typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03c41b9c(void*);

extern "C" s32 data_103ddce0;

namespace {
struct Instance {
    char padding_0[0x21C];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03c44278(void* object) {
    void* result;

    result = object;
    if (result == 0) {
        result = fn_0308e578(0x224U);
    }
    if (result != 0) {
        fn_03c41b9c(result);
        ((Instance*)result)->vtable = &data_103ddce0;
    }
    return result;
}

typedef void (*Method)(void*, int);

extern "C" void fn_03c1596c(void* list, void* entry);

namespace {
struct Table {
    char padding_0[0xC];
    Method method_c;
};

struct Entry {
    char padding_0[0x214];
    int value_214;
    char padding_218[4];
    Table* table_21c;
};
} // namespace

extern "C" void fn_03c4434c(void* owner, void* entry) {
    ((Entry*)entry)->value_214 = 0;
    if (entry != 0) {
        ((Entry*)entry)->table_21c->method_c(entry, 2);
        fn_03c1596c((char*)owner + 8, entry);
    }
}

extern "C" void fn_03c14788(int, int, int, int);

extern "C" void fn_03c443b0(int value, int index, int count) {
    fn_03c14788(value + 8, index, count, 0x224);
}

extern "C" void fn_03c14844(int);

extern "C" void fn_03c443bc(int value) { fn_03c14844(value + 8); }
