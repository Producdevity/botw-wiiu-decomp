extern "C" bool fn_02442678(void* p) { return false; }

extern "C" bool fn_02442700(void* p) { return (*(unsigned char*)((char*)p + 4) >> 1) & 1; }

extern "C" int fn_0244270c(void* object) { return (*(unsigned char*)((char*)object + 4)) & 1; }

extern "C" bool fn_02442718(void* p) { return true; }

extern "C" bool fn_02442724(void* p) { return true; }

extern "C" void fn_0244272c(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 64);
    out[1] = *(const float*)(q + 68);
    out[2] = *(const float*)(q + 72);
}
