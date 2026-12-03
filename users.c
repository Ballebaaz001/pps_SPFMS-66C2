#include <stdio.h> 
#include <string.h> 
#include <openssl/evp.h> 
#include <openssl/rand.h> 
#include "finance.h"
#define SALT_SIZE 16
 #define HASH_SIZE 32 
 #define ITERATIONS 200000
void bytesToHex(const unsigned char input[], int length, char output[]) { const char hex[] = "0123456789abcdef";
for (int i = 0; i < length; i++)
{
    output[i * 2] = hex[input[i] >> 4];
    output[i * 2 + 1] = hex[input[i] & 15];
}

output[length * 2] = '\0';}
int hexToBytes(const char input[], unsigned char output[], int length) { for (int i = 0; i < length; i++) { unsigned int value;
    if (sscanf(input + (i * 2), "%2x", &value) != 1)
        return 0;

    output[i] = (unsigned char)value;
}

return 1;}
int hashPassword(const char *password, unsigned char salt[], unsigned char hash[]) { if (RAND_bytes(salt, SALT_SIZE) != 1) return 0;
if (PKCS5_PBKDF2_HMAC(
        password,
        (int)strlen(password),
        salt,
        SALT_SIZE,
        ITERATIONS,
        EVP_sha256(),
        HASH_SIZE,
        hash) != 1)
{
    return 0;
}

return 1;}
void registerUser(void) { FILE *fp; char username[50]; char password[50]; char line[200]; char existingUsername[50];
unsigned char salt[SALT_SIZE];
unsigned char hash[HASH_SIZE];

char saltHex[SALT_SIZE * 2 + 1];
char hashHex[HASH_SIZE * 2 + 1];

printf("\n========== USER REGISTRATION ==========\n");

printf("Enter Username: ");
scanf(" %49[^\n]", username);

fp = fopen("users.txt", "a+");

if (fp == NULL)
{
    printf("\nUnable to open users.txt!\n");
    return;
}

rewind(fp);

while (fgets(line, sizeof(line), fp))
{
    if (sscanf(line, "%49[^|]", existingUsername) == 1)
    {
        if (strcmp(username, existingUsername) == 0)
        {
            printf("\nUsername already exists!\n");
            fclose(fp);
            return;
        }
    }
}

printf("Enter Password: ");
scanf(" %49[^\n]", password);

if (!hashPassword(password, salt, hash))
{
    printf("\nPassword hashing failed!\n");
    fclose(fp);
    return;
}

bytesToHex(salt, SALT_SIZE, saltHex);
bytesToHex(hash, HASH_SIZE, hashHex);

fseek(fp, 0, SEEK_END);

fprintf(fp, "%s|%s|%s\n", username, saltHex, hashHex);

fclose(fp);

printf("\nRegistration Successful!\n");}
int loginUser(void) { FILE *fp; char username[50]; char password[50]; char line[200];
printf("\n========== USER LOGIN ==========\n");

printf("Enter Username: ");
scanf(" %49[^\n]", username);

printf("Enter Password: ");
scanf(" %49[^\n]", password);

fp = fopen("users.txt", "r");

if (fp == NULL)
{
    printf("\nNo registered users found!\n");
    return 0;
}

while (fgets(line, sizeof(line), fp))
{
    char *first;
    char *second;

    line[strcspn(line, "\r\n")] = '\0';

    first = strchr(line, '|');

    if (first == NULL)
        continue;

    *first = '\0';

    if (strcmp(username, line) != 0)
        continue;

    second = strchr(first + 1, '|');

    if (second == NULL)
    {
        if (strcmp(password, first + 1) == 0)
        {
            fclose(fp);
            strcpy(currentUsername, username);
            loadTransactions();

            printf("\nLogin Successful! Welcome, %s!\n",
                   currentUsername);

            return 1;
        }
    }
    else
    {
        unsigned char salt[SALT_SIZE];
        unsigned char storedHash[HASH_SIZE];
        unsigned char enteredHash[HASH_SIZE];

        *second = '\0';

        if (strlen(first + 1) != SALT_SIZE * 2 ||
            strlen(second + 1) != HASH_SIZE * 2)
            continue;

        if (!hexToBytes(first + 1, salt, SALT_SIZE) ||
            !hexToBytes(second + 1, storedHash, HASH_SIZE))
            continue;

        if (PKCS5_PBKDF2_HMAC(
                password,
                (int)strlen(password),
                salt,
                SALT_SIZE,
                ITERATIONS,
                EVP_sha256(),
                HASH_SIZE,
                enteredHash) != 1)
            continue;

        if (memcmp(storedHash, enteredHash, HASH_SIZE) == 0)
        {
            fclose(fp);
            strcpy(currentUsername, username);
            loadTransactions();
            printf("\nLogin Successful! Welcome, %s!\n",
                   currentUsername);

            return 1;
        }
    }
}

fclose(fp);

printf("\nInvalid Username or Password!\n");
return 0;
}