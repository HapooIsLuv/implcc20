#include <stdio.h>
#include <implcc20.h>
#include <string.h>
#include <stdint.h>

int main() {
  printf("ChaCha20 implementation by hapooisluv\n");
  uint8_t key[32] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f};

  printf("Your key is: ");
  for (size_t i = 0; i < sizeof(key); i++) {
    printf("%02x", key[i]);
  }
  printf("\n");
  
  
  uint8_t nonce[12] = {0x00,0x00,0x00,0x09,0x00,0x00,0x00,0x4a,0x00,0x00,0x00,0x00};

  printf("Your nonce is: ");
  for (size_t i = 0; i < sizeof(nonce); i++) {
    printf("%02x", nonce[i]);
  }
  printf("\n");

  
  const uint8_t str[] = "Really nice message.";
  uint8_t output[64] = {0};
  if (cc20(output, key, nonce,(uint8_t *) str, sizeof(str)) < 0) {
    fprintf(stderr, "Encryption has failed...\n");
    return -1;
  }

  printf("Ciphertext: ");

  for (size_t i = 0; i < strlen((char *)str); i++) {
    printf("%02x ", output[i]);
  }

  printf("\n");

  return 0;
}
