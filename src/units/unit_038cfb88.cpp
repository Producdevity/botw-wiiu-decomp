extern "C" void fn_038cfbcc(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}
