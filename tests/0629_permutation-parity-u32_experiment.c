#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <bitvanta/permutation_parity_u32.h>
static uint64_t cases;
static int check(uint32_t *p, size_t n){uint8_t got=9u;unsigned inv=0;for(size_t i=0;i<n;i++)for(size_t j=i+1;j<n;j++)inv+=(p[i]>p[j]);if(!bitvanta_permutation_parity_u32(p,n,&got)||got!=(inv&1u))return 0;cases++;return 1;}
static int permute(uint32_t *p,unsigned n,unsigned at){if(at==n)return check(p,n);for(unsigned i=at;i<n;i++){uint32_t t=p[at];p[at]=p[i];p[i]=t;if(!permute(p,n,at+1))return 0;t=p[at];p[at]=p[i];p[i]=t;}return 1;}
int main(void){uint32_t p[32];for(unsigned n=1;n<=8;n++){for(unsigned i=0;i<n;i++)p[i]=i;if(!permute(p,n,0))return 1;}uint32_t dup[]={0,1,1};uint8_t out=77;if(bitvanta_permutation_parity_u32(dup,3,&out)||out!=77||bitvanta_permutation_parity_u32(NULL,1,&out)||bitvanta_permutation_parity_u32((uint32_t[]){0},1,NULL)||bitvanta_permutation_parity_u32((uint32_t[]){0},0,&out)||bitvanta_permutation_parity_u32((uint32_t[]){0},33,&out)||bitvanta_permutation_parity_u32((uint32_t[]){2},1,&out)||out!=77)return 2;printf("%llu exhaustive permutations n=1..8 + invalids PASS\n",(unsigned long long)cases);return 0;}
