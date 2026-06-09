#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <bcrypt.h>
#include "password.h"

#define SALT_SIZE 16
#define HASH_SIZE 32
#define PBKDF2_ITERATIONS 600000

static void bytes_to_hex(const unsigned char *bytes, int size, char *hex) {
    static const char digits[] = "0123456789abcdef";
    int i;

    for (i = 0; i < size; i++) {
        hex[i * 2] = digits[bytes[i] >> 4];
        hex[i * 2 + 1] = digits[bytes[i] & 15];
    }
    hex[size * 2] = '\0';
}

static int hex_to_bytes(const char *hex, unsigned char *bytes, int size) {
    int i;

    if ((int)strlen(hex) != size * 2) {
        return 0;
    }

    for (i = 0; i < size; i++) {
        unsigned int value;
        if (sscanf(hex + i * 2, "%2x", &value) != 1) {
            return 0;
        }
        bytes[i] = (unsigned char)value;
    }
    return 1;
}

/* PBKDF2 repeatedly hashes password + salt to slow down password guessing. */
static int calculate_hash(const char *password, const unsigned char *salt,
                          unsigned char *hash) {
    BCRYPT_ALG_HANDLE algorithm = NULL;
    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm, BCRYPT_SHA256_ALGORITHM, NULL, BCRYPT_ALG_HANDLE_HMAC_FLAG);

    if (status < 0) {
        return 0;
    }

    status = BCryptDeriveKeyPBKDF2(
        algorithm, (PUCHAR)password, (ULONG)strlen(password), (PUCHAR)salt,
        SALT_SIZE, PBKDF2_ITERATIONS, hash, HASH_SIZE, 0);
    BCryptCloseAlgorithmProvider(algorithm, 0);
    return status >= 0;
}

int protect_password(const char *password, char *salt_hex, char *hash_hex) {
    unsigned char salt[SALT_SIZE];
    unsigned char hash[HASH_SIZE];

    if (BCryptGenRandom(NULL, salt, SALT_SIZE,
                        BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0 ||
        !calculate_hash(password, salt, hash)) {
        return 0;
    }

    bytes_to_hex(salt, SALT_SIZE, salt_hex);
    bytes_to_hex(hash, HASH_SIZE, hash_hex);
    return 1;
}

int verify_password(const char *password, const char *salt_hex,
                    const char *expected_hash_hex) {
    unsigned char salt[SALT_SIZE];
    unsigned char expected_hash[HASH_SIZE];
    unsigned char calculated_hash[HASH_SIZE];
    unsigned char difference = 0;
    int i;

    if (!hex_to_bytes(salt_hex, salt, SALT_SIZE) ||
        !hex_to_bytes(expected_hash_hex, expected_hash, HASH_SIZE) ||
        !calculate_hash(password, salt, calculated_hash)) {
        return 0;
    }

    for (i = 0; i < HASH_SIZE; i++) {
        difference |= expected_hash[i] ^ calculated_hash[i];
    }
    return difference == 0;
}
