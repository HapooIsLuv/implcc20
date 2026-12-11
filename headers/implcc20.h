#ifndef IMPLCC20_H
#define IMPLCC20_H

#include <stdint.h>
#include <stddef.h>

int generate_key(uint8_t *buf, const size_t buflen);
int generate_nonce(uint8_t *buf, const size_t buflen);

void generate_keystream(uint8_t *key, uint8_t *nonce, uint32_t counter, uint8_t *keystream_buf);

int cc20(
    uint8_t *output,
    uint8_t *key,
    uint8_t *nonce,
    uint8_t *msg,
    const size_t len
);

int fill_matrix(
  uint32_t *matrix,
  size_t matrix_offset,
  const uint8_t *contents,
  size_t content_size
);

void print_matrix_contents(uint32_t *matrix);

void mix_matrix_qround(uint32_t *matrix, int ia, int ib, int ic, int id);
void mix_matrix_round(uint32_t *matrix, int (*mix_orders)[4]);

void matrix_to_keystream_blocks(
    uint8_t *keystream,
    const uint32_t *matrix
);
 

#endif
