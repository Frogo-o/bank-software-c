#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "operations.h"
#include "persistence.h"

int main(void) {
    Bank bank = {0};
    Bank loaded = {0};
    User *alice;
    User *bob;
    Account *alice_account;
    Account *bob_account;
    Bank id_bank = {0};

    remove("users.txt");
    remove("accounts.txt");
    remove("transactions.txt");

    assert(register_user(&bank, "alice", "secret") == 1);
    assert(register_user(&bank, "bob", "secret") == 1);
    assert(register_user(&bank, "alice", "different") == 0);
    assert(login_user(&bank, "alice", "wrong") == NULL);

    alice = login_user(&bank, "alice", "secret");
    bob = login_user(&bank, "bob", "secret");
    assert(alice != NULL && bob != NULL);
    alice_account = find_account_by_owner(&bank, alice->id);
    bob_account = find_account_by_owner(&bank, bob->id);
    assert(alice_account != NULL && bob_account != NULL);

    assert(strlen(alice->password_salt) == PASSWORD_SALT_HEX_SIZE - 1);
    assert(strlen(alice->password_hash) == PASSWORD_HASH_HEX_SIZE - 1);
    assert(strcmp(alice->password_salt, bob->password_salt) != 0);
    assert(strcmp(alice->password_hash, bob->password_hash) != 0);
    assert(deposit(alice_account, 100.0) == 1);
    assert(deposit(alice_account, -1.0) == 0);
    assert(withdraw(alice_account, 25.0) == 1);
    assert(withdraw(alice_account, 100.0) == 0);
    assert(alice_account->balance == 75.0);

    assert(queue_transfer(&bank, alice_account, "BG000002", 30.0) == 1);
    assert(queue_transfer(&bank, alice_account, "DOES_NOT_EXIST", 1.0) == 0);
    assert(bank.transaction_count == 1);
    assert(strcmp(bank.transactions[0].operation_code, "TRANSFER") == 0);
    assert(alice_account->balance == 75.0 && bob_account->balance == 0.0);

    assert(save_bank(&bank) == 1);
    load_bank(&loaded);
    assert(loaded.count == 2);
    assert(loaded.account_count == 2);
    assert(loaded.transaction_count == 1);
    assert(login_user(&loaded, "alice", "secret") != NULL);

    assert(process_transactions(&loaded) == 1);
    assert(loaded.transaction_count == 0);
    alice_account = find_account_by_number(&loaded, "BG000001");
    bob_account = find_account_by_number(&loaded, "BG000002");
    assert(alice_account != NULL && bob_account != NULL);
    assert(alice_account->balance == 45.0 && bob_account->balance == 30.0);

    assert(queue_transfer(&loaded, alice_account, "BG000002", 100.0) == 1);
    assert(process_transactions(&loaded) == 0);
    assert(alice_account->balance == 45.0 && bob_account->balance == 30.0);

    assert(save_bank(&loaded) == 1);

    assert(register_user(&id_bank, "high_id", "pass") == 1);
    id_bank.users[0].id = 50;
    id_bank.accounts[0].owner_id = 50;
    assert(register_user(&id_bank, "next_id", "pass") == 1);
    assert(id_bank.users[1].id == 51);
    assert(strcmp(id_bank.accounts[1].account_number, "BG000051") == 0);

    printf("ALL TESTS PASSED\n");
    printf("Alice: %.2f, Bob: %.2f, Pending: %d\n",
           alice_account->balance, bob_account->balance,
           loaded.transaction_count);
    return 0;
}
