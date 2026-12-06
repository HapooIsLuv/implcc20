#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include <sys/random.h>
#include <string.h>

#include <implcc20.h>
#include <helper.h>

void print_matrix_contents(uint32_t *matrix) {
  // Inspect matrix
  for (int i = 0; i < 16; i++) {
    printf("matrix cell %d: %08x\n", i, matrix[i]);
  }
  printf("\n");
}

// {{a,b,c,d}, {a,b,c,d}}
void mix_matrix_round(uint32_t *matrix, int (*mix_orders)[4]) {
  for (int i = 0; i < 4; i++) {
    mix_matrix_qround(
        matrix,
        mix_orders[i][0],
        mix_orders[i][1],
        mix_orders[i][2],
        mix_orders[i][3]
    );
  }
}


// i stands for index. a is just block.
void mix_matrix_qround(uint32_t *matrix, int ia, int ib, int ic, int id) {
  matrix[ia] += matrix[ib];
  matrix[id] ^= matrix[ia];
  matrix[id]  = rotl32(matrix[id], 16);
  matrix[ic] += matrix[id];
  matrix[ib] ^= matrix[ic]; 
  matrix[ib]  = rotl32(matrix[ib], 12);
  matrix[ia] += matrix[ib];
  matrix[id] ^= matrix[ia];
  matrix[id]  = rotl32(matrix[id], 8);
  matrix[ic] += matrix[id];
  matrix[ib] ^= matrix[ic];
  matrix[ib]  = rotl32(matrix[ib], 7);
}


#define CELL_OFFSET 4
int fill_matrix(
  uint32_t *matrix,
  size_t matrix_offset,
  const uint8_t *contents,
  size_t content_size
) {
  uint32_t cell;
  size_t remaining = content_size;
  int content_cell_offset = 0;

  while (remaining > 0) {
    cell = load32_le_with_offset(contents, content_cell_offset);
    content_cell_offset += CELL_OFFSET;
    matrix[matrix_offset++] = cell;
    remaining -= CELL_OFFSET;
  }

  return 0;
}

#define CHACHA20_WORDS 16
void matrix_to_keystream_blocks(
    uint8_t *keystream,
    const uint32_t *matrix
) {
  for (size_t i = 0; i < CHACHA20_WORDS; i++) {
    uint32_t word = matrix[i];

    keystream[i * 4 + 0] = (word >>  0) & 0xFF;
    keystream[i * 4 + 1] = (word >>  8) & 0xFF;
    keystream[i * 4 + 2] = (word >> 16) & 0xFF;
    keystream[i * 4 + 3] = (word >> 24) & 0xFF;
  }
}

int generate_key(uint8_t *buf, const size_t buflen) {
  if (buflen != 32) {
    errno = EINVAL;
    return -1;
  }

  if (getrandom(buf, buflen, 0) < 0) {
    perror("getrandom");
    return -1;
  }

  return 0;
}

int generate_nonce(uint8_t *buf, const size_t buflen) {
  if (buflen != 12) {
    errno = EINVAL;
    return -1;
  }

  if (getrandom(buf, buflen, 0) < 0) {
    perror("getrandom");
    return -1;
  }

  return 0;
}

void xor_keystream(
    const uint8_t *msg,
    const uint8_t *keystream,
    uint8_t *output,
    size_t len
) {
  for (size_t i = 0; i < len; i++) {
    output[i] = msg[i] ^ keystream[i];
  }
}

void generate_keystream(uint8_t *key, uint8_t *nonce, uint8_t *keystream_buf) {
  // set up matrix
  uint32_t matrix[16] = {0};
  // set cell 0 - 3 (1 - 4) with constants
  matrix[0] = 0x61707865;
  matrix[1] = 0x3320646e;
  matrix[2] = 0x79622d32;
  matrix[3] = 0x6b206574;

  
  // set matrix cell 4 - 11 ( 5 -12) with key (little endian)
  #define KEY_MATRIX_OFFSET 4
  #define KEY_SIZE 32
  fill_matrix(
      matrix,
      KEY_MATRIX_OFFSET,
      key,
      KEY_SIZE
  );

  // set matrix cell 12 (13) with counter
  // set starting counter
  #define COUNTER_MATRIX_OFFSET 12
  #define COUNTER_SIZE 4
  uint8_t counter[] = {0x01, 0x00, 0x00, 0x00};
  fill_matrix(
      matrix,
      COUNTER_MATRIX_OFFSET,
      counter,
      COUNTER_SIZE
  );

  // set matrix cell 13 - 15 (14 - 16) with nonce
  #define NONCE_MATRIX_OFFSET 13
  #define NONCE_SIZE 12
  fill_matrix(
      matrix,
      NONCE_MATRIX_OFFSET,
      nonce,
      NONCE_SIZE
  );

  printf("Original Matrix contents\n");
  print_matrix_contents(matrix);

  // mixing the matrix
  // make a copy of a matrix
  uint32_t original_matrix[16];
  memcpy(original_matrix, matrix, sizeof(matrix));

  int column_round_order[4][4] = {
      {0, 4, 8, 12},
      {1, 5, 9, 13},
      {2, 6, 10,14},
      {3, 7, 11,15}
    };

  int diagonal_round_order[4][4] = {
      {0, 5, 10, 15},
      {1, 6, 11, 12},
      {2, 7, 8,  13},
      {3, 4, 9,  14}
  };


  for (int i = 0; i < 10; i++) {
    mix_matrix_round(matrix, column_round_order);
    mix_matrix_round(matrix, diagonal_round_order);
  }

  // Add the original values from original matrix into cloned matrix
  add_matrix(matrix, original_matrix);

  print_matrix_contents(matrix);

  // now convert the matrix into 64-byte keystream block
  matrix_to_keystream_blocks(keystream_buf, matrix);

  printf("Keystream: ");

  for (int i = 0; i < 64; i++) {
    printf("%02x ", keystream_buf[i]);
  }

  printf("\n");

}

int cc20(
    uint8_t *ciphertext,
    uint8_t *key,
    uint8_t *nonce,
    uint8_t *plaintext,
    size_t plaintxt_len
) {
  uint8_t keystream[64];

  size_t offset = 0;
  uint32_t counter = 0;

  while (offset < plaintxt_len) {
    generate_keystream(key, nonce, keystream);

    size_t block_size = plaintxt_len - offset;

    if (block_size > 64) { block_size = 64; }

    // xor the key stream with the message to get cypher
    xor_keystream(plaintext + offset, keystream, ciphertext + offset, plaintxt_len);

    offset += block_size;
    counter++; 
  }

  return 0;
}
