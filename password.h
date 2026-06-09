#ifndef PASSWORD_H
#define PASSWORD_H

int protect_password(const char *password, char *salt_hex, char *hash_hex);
int verify_password(const char *password, const char *salt_hex,
                    const char *expected_hash_hex);

#endif
