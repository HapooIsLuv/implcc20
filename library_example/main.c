#include <stdio.h>
#include <stdint.h>
#include <implcc20.h>
#include <string.h>

int main() {
  uint8_t key[32]; // 256-bit key
  if (generate_key(key, sizeof(key)) < 0) {
    perror("generate_key");
    return 1;
  }

  printf("Your key:");
  for (size_t i = 0; i < sizeof(key); i++) {
    printf("%02x", key[i]);
  }
  printf("\n");

  uint8_t nonce[12]; // 96-bit nonce
  if (generate_nonce(nonce, sizeof(nonce)) < 0) {
    perror("generate_nonce");
    return 1;
  }

  printf("Your nonce:");
  for (size_t i = 0; i < sizeof(nonce); i++) {
    printf("%02x", nonce[i]);
  }
  printf("\n");


  uint8_t str[64];
  uint8_t output[64];
  
  if (fgets(str, sizeof(str), stdin) == NULL) {
    perror("fgets");
    return 1;
  }
  str[strcspn(str, "\n")] = '\0';

  if (cc20(output, key, nonce, (uint8_t *) str, sizeof(str)) < 0) {
    perror("cc20 failed");
    return 1;
  }

  printf("result of encryption:");
  for (size_t i = 0; i < sizeof(output); i++) {
    printf("%02x", output[i]);
  }
  printf("\n");

  return 0;
}
