#include "minunit.h"
#include <hashmaps.h>
#include <login.h>
#include <assert.h>

users_map *map = NULL;

char *username1 = "usr_1";
char *password1 = "23456";
char *new_password1 = "12345";
char *age1 = "90";
char *nationality1 = "Ghana";

char *username2 = "usr_2";
char *password2 = "3456";
char *new_password2 = "1234";
char *age2 = "40";
char *nationality2 = "China";

char *test_create()
{
    map = hashmap_create(NULL, NULL);
    mu_assert(map != NULL, "Failed to create map.");
    
    int result1 = create_account(map, username1, password1, age1, nationality1);
    mu_assert(result1 == 0, "Failed to create account.");
    
    int result2 = create_account(map, username2, password2, age2, nationality2);
    mu_assert(result2 == 0, "Failed to create account.");
    return NULL;
}

char *test_login()
{
    int result = login_to_account(map, username1, password1);
    mu_assert(result != -2, "Username not found.");
    mu_assert(result == 0, "Login for account 1 failed.");
    
    result = login_to_account(map, username2, password2);
    mu_assert(result != -2, "Username not found.");
    mu_assert(result == 0, "Login for account 2 failed.");
    return NULL;
}

char *test_delete()
{
    int result = delete_account(map, username1, password1);
    mu_assert(result != -2, "Username not found.");
    mu_assert(result == 0, "Deletion failed.");
    return NULL;
}

char *test_change()
{
    int result = create_account(map, username1, password1, age1, nationality1);
    mu_assert(result == 0, "Failed to create account.");

    result = change_password(map, username1, password1, new_password1);
    mu_assert(result != -2, "Username not found.");
    mu_assert(result != -3, "Account not retrieved.");
    mu_assert(result == 0, "Password change failed.");
    return NULL;
}

char *test_list()
{
    list_users(map);
    return NULL;
}


char *all_tests()
{
    mu_suite_start();

    mu_run_test(test_create);
    mu_run_test(test_login);
    mu_run_test(test_delete);
    mu_run_test(test_change);
    mu_run_test(test_list);

    return NULL;
}

RUN_TESTS(all_tests);

//use bstrings later after success.
