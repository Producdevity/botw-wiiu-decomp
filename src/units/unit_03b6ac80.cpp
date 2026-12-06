extern "C" unsigned char data_10597bf4[];

extern "C" void* fn_03b5f3c8() { return data_10597bf4; }

extern "C" void fn_04347d50(int, int, int, int, int, int);

extern "C" void fn_03b5f3d4(int value, int index, int count, int extra) {
    fn_04347d50(value, index, 9, count, 0, extra);
}

extern "C" void fn_04347d40(int, int, int, int);

extern "C" void fn_03b5f3e8(int value, int index, int count) {
    fn_04347d40(value, count, index, 1);
}

extern "C" void fn_03b5f3fc(int value, int index, int count) {
    fn_04347d40(value, index, 0, count);
}

extern "C" void* fn_03b61e8c(void* object) { return (char*)object + (*(int*)((char*)object + 20)); }

typedef signed char s8;

typedef int s32;

extern "C" void fn_03b64ef4(void*);

namespace {
struct ValueFlagResetTarget {
    char unknown_0[0x4B4];
    s32 value_4b4;
    char unknown_4b8[4];
    s8 flag_4bc;
    char unknown_4bd[3];
    s32 value_4c0;
};
} // namespace

extern "C" void fn_03b639ac(void* object) {
    static_cast<ValueFlagResetTarget*>(object)->value_4c0 = -1;
    static_cast<ValueFlagResetTarget*>(object)->value_4b4 = 0;
    fn_03b64ef4(object);
    static_cast<ValueFlagResetTarget*>(object)->flag_4bc = 0;
}

extern "C" void fn_03b649ec(void*) {}

extern "C" void fn_03b649f0(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03b649f4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(32));
    if (context) {
        context[4] = 0;
        context[5] = 0;
        context[6] = 0;
        context[7] = 0;
        context[0] = 0;
        context[1] = 0;
        context[2] = 0;
        context[3] = 0;
    }
    return context;
}

extern "C" void* fn_03b64b84(void* p, int i) { return *(char**)((char*)p + 8) + i * 1612; }

extern "C" int fn_03b64d94(int value) { return value & 0xfffff; }

extern "C" int fn_03b64d9c(int value) { return value | 0xd0600000; }

extern "C" void fn_03b67478(char* self, unsigned index, int first, int second) {
    if (index >= 8)
        return;
    *(int*)(self + index * 4 + 5932) = second;
    *(int*)(self + index * 4 + 5892) = first;
}

extern "C" void fn_03b6757c(void* object, void* other) {
    *(int*)((char*)other + 264) = *(int*)((char*)object + 1168);
}

namespace {
struct Block {
    signed char flag;
    char unknown_1[3];
    int values[15];
};
} // namespace

extern "C" void fn_03b67bf4(void* object) {
    static_cast<Block*>(object)->values[3] = 0;
    static_cast<Block*>(object)->values[10] = 0;
    static_cast<Block*>(object)->values[0] = 0;
    static_cast<Block*>(object)->values[6] = 0;
    static_cast<Block*>(object)->values[13] = 0;
    static_cast<Block*>(object)->values[2] = 0;
    static_cast<Block*>(object)->values[8] = 0;
    static_cast<Block*>(object)->values[5] = 0;
    static_cast<Block*>(object)->values[12] = 0;
    static_cast<Block*>(object)->values[11] = 0;
    static_cast<Block*>(object)->flag = 0;
    static_cast<Block*>(object)->values[14] = 0;
    static_cast<Block*>(object)->values[9] = 0;
    static_cast<Block*>(object)->values[1] = 0;
    static_cast<Block*>(object)->values[4] = 0;
    static_cast<Block*>(object)->values[7] = 0;
}

extern "C" void fn_03b68188(void* object, int value, int index, int count, int extra) {
    *(int*)((char*)object + 24) = extra;
    *(int*)((char*)object + 16) = index;
    *(int*)((char*)object + 20) = count;
}

typedef unsigned char u8;

typedef float f32;

extern "C" void fn_03b68268(void*, int, int, int);

extern "C" void fn_03b68320(void*, float, float);

namespace {
struct Settings {
    char unknown_0[8];
    u8 value_8;
    u8 value_9;
    u8 value_a;
    char unknown_b[1];
    f32 value_c;
    f32 value_10;
};
} // namespace

extern "C" void fn_03b68354(void* object, void* settings) {
    fn_03b68268(object, ((Settings*)settings)->value_a, ((Settings*)settings)->value_8,
                ((Settings*)settings)->value_9);
    fn_03b68320(object, ((Settings*)settings)->value_c, ((Settings*)settings)->value_10);
}

extern "C" void fn_03b683ec(void* p) { *(int*)((char*)p + 12) = 0; }

extern "C" void fn_03b684d4(void*) {}

extern "C" int fn_03b6865c(void* object, int value) {
    *(int*)object = value;
    return 1;
}

extern "C" void fn_03b68668(void* p) { *(int*)((char*)p + 0) = -1; }

namespace {
struct Pair {
    int first;
    int second;
};
} // namespace

extern "C" void fn_04348588(int, int, int);

extern "C" void fn_043486d0(int, int, int);

extern "C" void fn_03b68674(int* handle, void* pair, int first, int second) {
    if (first != 0) {
        fn_043486d0(*handle, ((Pair*)pair)->second, ((Pair*)pair)->first);
    }
    if (second != 0) {
        fn_04348588(*handle, ((Pair*)pair)->second, ((Pair*)pair)->first);
    }
}

extern "C" void fn_03b687a0(void* object, int value, int index, int count) {
    *(int*)((char*)object + 4) = index;
    *(int*)object = count;
    *(int*)((char*)object + 8) = value;
}

extern "C" void fn_043483e0(int, void*, int, int);

extern "C" void fn_03b6880c(int value, void* object, int index, int count, int extra) {
    if (value != -1)
        fn_043483e0(value, object, count, extra);
}

extern "C" int data_10597ce0;

extern "C" int fn_03b6ac68() { return data_10597ce0; }

extern "C" unsigned char data_10597c34[];

extern "C" void* fn_03b6ac74() { return data_10597c34; }
