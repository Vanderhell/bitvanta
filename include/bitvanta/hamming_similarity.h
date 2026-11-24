#ifndef BITVANTA_API_HAMMING_SIMILARITY_H
#define BITVANTA_API_HAMMING_SIMILARITY_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool bitvanta_hamming_similarity_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *similarity_q16);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_HAMMING_SIMILARITY_H */
