#ifndef HELPER_H
#define HELPER_H

uint32_t load32_le_with_offset(const uint8_t *ptr, size_t offset) {
  return ((uint32_t)ptr[offset])  |
         ((uint32_t)ptr[offset + 1] << 8)  |
         ((uint32_t)ptr[offset + 2] << 16) |
         ((uint32_t)ptr[offset + 3] << 24) ;
}

uint32_t rotl32(uint32_t x, unsigned int n) {
  n = n % 32;
  return (x << n) | (x >> (32 - n));
}

void add_matrix(uint32_t *matrix_a, uint32_t *matrix_b) {
  matrix_a[0] += matrix_b[0];
  matrix_a[1] += matrix_b[1];
  matrix_a[2] += matrix_b[2]; 
  matrix_a[3] += matrix_b[3]; 
  matrix_a[4] += matrix_b[4]; 
  matrix_a[5] += matrix_b[5];
  matrix_a[6] += matrix_b[6];
  matrix_a[7] += matrix_b[7];
  matrix_a[8] += matrix_b[8];
  matrix_a[9] += matrix_b[9];
  matrix_a[10] += matrix_b[10];
  matrix_a[11] += matrix_b[11];
  matrix_a[12] += matrix_b[12];
  matrix_a[13] += matrix_b[13];
  matrix_a[14] += matrix_b[14];
  matrix_a[15] += matrix_b[15];
}

#endif
