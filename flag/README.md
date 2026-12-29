# Vector

Flag parser inspired by Go's flag package.

## Usage

Create a parser

```c
flag_Parser p = flag_new(argc, argv);
```

Declare a flag

```c
// long *flag_long(flag_Parser *p, char *name, long default_val, char *usage);
long *n = flag_long(&p, "n", 0, "a number");
char **user = flag_str(&p, "user", 0, "get user name");
```

Parse the arguments

```c
flag_parse(&p);
```

A standalone `--` ends flag parsing. For example, `-n 7 -- -n 42` leaves
`*n` at `7`. The last two arguments are available as `p.tail_argc` (2)
and `p.tail_argv` (pointing to `-n` in the original argument array).
Without a separator these fields are `0` and `NULL`.

`flag_nargs` and `flag_arg` include the arguments after `--` in order,
following any earlier positional arguments. A `--` consumed as a flag
value (as in `--user --`) is still a value.

Cleanup

```c
flag_free(&p);
```

---

On the terminal:
```sh
# both - and -- are accepted
$ program -n 200 --user root
```

## Dependencies
`flag` depends on the `bstr` and `vector` libraries to function.
