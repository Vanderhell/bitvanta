#include <bitvanta/distance_hamming_bytes_u32.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stddef.h>

static uint32_t next(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
static uint32_t oracle(const uint8_t *a,const uint8_t *b,uint32_t n) {
    uint32_t i,count=0u; for(i=0u;i<n;++i) count+=(a[i]!=b[i]); return count;
}
static void check(const uint8_t *a,const uint8_t *b,uint32_t n) {
    uint32_t got=UINT32_MAX,reverse=UINT32_MAX; CHECK(bitvanta_distance_hamming_bytes_u32(a,b,n,&got));
    CHECK(bitvanta_distance_hamming_bytes_u32(b,a,n,&reverse));
    CHECK(got==oracle(a,b,n)); CHECK(got==reverse); CHECK(got<=n);
}
int main(void) {
    uint32_t a,b,code,seed=UINT32_C(0x1931cafe),trial,i,j,n;
    uint8_t x[64],y[64];
    for(a=0u;a<256u;++a) for(b=0u;b<256u;++b) {
        uint8_t p=(uint8_t)a,q=(uint8_t)b; uint32_t got=99u;
        CHECK(bitvanta_distance_hamming_bytes_u32(&p,&q,1u,&got)); CHECK(got==(uint32_t)(a!=b));
    }
    /* Exhaust all pairs of sequences of lengths 0..4 over {0,1,255}. */
    for(n=0u;n<=4u;++n) {
        uint32_t total=1u; for(i=0u;i<n;++i) total*=3u;
        for(a=0u;a<total;++a) for(b=0u;b<total;++b) {
            code=a; for(i=0u;i<n;++i){x[i]=(uint8_t)((code%3u)==2u?255u:code%3u);code/=3u;}
            code=b; for(i=0u;i<n;++i){y[i]=(uint8_t)((code%3u)==2u?255u:code%3u);code/=3u;}
            check(x,y,n);
        }
    }
    for(trial=0u;trial<100000u;++trial) {
        n=next(&seed)%65u; for(i=0u;i<n;++i){x[i]=(uint8_t)next(&seed);y[i]=(uint8_t)next(&seed);} check(x,y,n);
    }
    code=77u; CHECK(bitvanta_distance_hamming_bytes_u32(0,0,0u,&code)&&code==0u);
    code=77u; CHECK(!bitvanta_distance_hamming_bytes_u32(0,y,1u,&code)&&code==77u);
    CHECK(!bitvanta_distance_hamming_bytes_u32(x,y,1u,0));
    for(j=0u;j<64u;++j)x[j]=y[j]=(uint8_t)j;
    check(x,y,64u);
    return 0;
}
