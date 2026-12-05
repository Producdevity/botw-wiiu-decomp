typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MULS0(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_03f6d37c(FloatPair* output, const FloatPair* left, const FloatPair* right) {
    const FloatPair right_0 = right[0];
    const FloatPair left_0 = left[0];
    const FloatPair left_1 = left[1];
    const FloatPair product_2 = __PS_MULS0(left_1, right_0);
    output[0] = __PS_MULS0(left_0, right_0);
    output[1] = product_2;
}

extern "C" unsigned char data_105bb110[];

extern "C" void* fn_03f6d718() { return data_105bb110; }

extern "C" unsigned char data_105bb120[];

extern "C" void* fn_03f6d724() { return data_105bb120; }

namespace {
struct Values {
    float v0;
    float v1;
    float v2;
    float v3;
};
} // namespace

extern "C" int fn_03f6d76c(void* object) {
    float second;
    float fourth;
    float highValue;
    int lowIndex;
    float lowValue;
    int highIndex;
    second = ((Values*)object)->v1;
    lowValue = ((Values*)object)->v0;
    lowIndex = 0;
    if (!(lowValue > second)) {
        lowValue = second;
        lowIndex = 1;
    }
    highValue = ((Values*)object)->v2;
    fourth = ((Values*)object)->v3;
    highIndex = 2;
    if (!(highValue > fourth)) {
        highValue = fourth;
        highIndex = 3;
    }
    if (!(lowValue > highValue)) {
        return highIndex;
    }
    return lowIndex;
}

extern "C" void fn_03f6d820(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[0];
    output[1] = input[1];
}

typedef __vec2x32float__ Pair;

extern "C" Pair __PS_SUB(Pair, Pair) __attribute__((const));

extern "C" void fn_03f6d9c8(void* object, void* other, void* third) {
    *(Pair*)object = __PS_SUB(*(Pair*)other, *(Pair*)third);
}

extern "C" Pair __PS_MUL(Pair, Pair) __attribute__((const));

extern "C" void fn_03f6d9dc(void* object, void* other, void* third) {
    *(Pair*)object = __PS_MUL(*(Pair*)other, *(Pair*)third);
}

extern "C" unsigned char data_103fdca0[];

extern "C" void* fn_03f6db64() { return data_103fdca0; }
