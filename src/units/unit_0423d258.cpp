extern "C" void fn_0423bd10(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_0423bd24(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[2];
    output[1] = input[3];
}

extern "C" void fn_0423bd38(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[4];
    output[1] = input[5];
}

extern "C" void fn_0423bd4c(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[6];
    output[1] = input[7];
}

typedef __vec2x32float__ FloatPair;

extern "C" FloatPair __PS_MERGE00(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_0423bd60(FloatPair* output, const FloatPair* input) {
    const FloatPair input_1 = input[1];
    const FloatPair result_1 = __PS_MERGE00(input_1, input_1);
    output[0] = result_1;
    output[1] = result_1;
    const FloatPair input_3 = input[3];
    const FloatPair result_2 = __PS_MERGE00(input_3, input_3);
    output[2] = result_2;
    output[3] = result_2;
    const FloatPair input_5 = input[5];
    const FloatPair result_3 = __PS_MERGE00(input_5, input_5);
    output[4] = result_3;
    output[5] = result_3;
    const FloatPair input_7 = input[7];
    const FloatPair result_4 = __PS_MERGE00(input_7, input_7);
    output[6] = result_4;
    output[7] = result_4;
}

extern "C" FloatPair __PS_MERGE11(FloatPair, FloatPair) __attribute__((const));

extern "C" void fn_0423be78(FloatPair* output, const FloatPair* input) {
    const FloatPair input_0 = input[0];
    output[0] = __PS_MERGE00(input_0, input_0);
    const FloatPair input_0_after_1 = input[0];
    output[1] = __PS_MERGE11(input_0_after_1, input_0_after_1);
    const FloatPair input_1 = input[1];
    output[2] = __PS_MERGE00(input_1, input_1);
    const FloatPair input_1_after_1 = input[1];
    output[3] = __PS_MERGE11(input_1_after_1, input_1_after_1);
}
