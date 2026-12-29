#include "flag.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
   {
      char *argv[] = { "before", "-n", "7", "--", "--n=42", "-v", "--", "after" };
      flag_Parser p = flag_new(sizeof(argv) / sizeof(argv[0]), argv);
      long *n = flag_long(&p, "n", 0, "a number");
      bool *verbose = flag_bool(&p, "v", false, "verbose");

      flag_parse(&p);
      assert(flag_parsed(&p));
      assert(*n == 7);
      assert(!*verbose);
      assert(p.tail_argc == 4);
      assert(p.tail_argv == argv + 4);
      assert(flag_nargs(&p) == 5);
      assert(flag_arg(&p, 0) == argv[0]);
      for (size_t i = 0; i < 4; i++) {
         assert(flag_arg(&p, i + 1) == argv[i + 4]);
      }
      assert(flag_arg(&p, 5) == NULL);
      flag_free(&p);
   }

   {
      char *argv[] = { "--name", "--", "-v", "--" };
      flag_Parser p = flag_new(sizeof(argv) / sizeof(argv[0]), argv);
      char **name = flag_str(&p, "name", "", "a name");
      bool *verbose = flag_bool(&p, "v", false, "verbose");

      flag_parse(&p);
      assert(*name == argv[1]);
      assert(*verbose);
      assert(p.tail_argc == 0);
      assert(p.tail_argv == argv + 4);
      assert(flag_nargs(&p) == 0);
      assert(flag_arg(&p, 0) == NULL);
      flag_free(&p);
   }

   char *argv[] = { "--test=77", "--funnyno", "69420", "first_remaining", "--is-true", "-pi",
      "3.14159265359", "--hello:world", "second remaining" };
   int argc = sizeof(argv) / sizeof(argv[0]);

   flag_Parser p = flag_new(argc, argv);
   assert(flag_nflags(&p) == 0);
   long *funny_num = flag_long(&p, "funnyno", 0, "the funny number");
   char **hello = flag_str(&p, "hello", "test", "says hello");
   double *pi = flag_double(&p, "pi", 9.3, "the number for pi");
   long *test = flag_long(&p, "test", 99, "get number 99 or something else");
   bool *is_true = flag_bool(&p, "is-true", false, "returns true when used");
   assert(flag_nflags(&p) == 5);

   assert(flag_parsed(&p) == false);
   flag_parse(&p);
   assert(flag_parsed(&p) == true);
   assert(p.tail_argc == 0);
   assert(p.tail_argv == NULL);

   assert(flag_nargs(&p) == 2);
   assert(strcmp(flag_arg(&p, 0), "first_remaining") == 0);
   assert(strcmp(flag_arg(&p, 1), "second remaining") == 0);

   assert(*funny_num == 69420);
   assert(strcmp(*hello, "world") == 0);
   assert(*pi == 3.14159265359);
   assert(*test == 77);
   assert(*is_true);

   flag_free(&p);
   puts("test passed.");
}
