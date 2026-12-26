# C Utilities

**c_utils** is a collection of single-header libraries written in C. It aims to provide useful tools like dynamic arrays, strings and much more. The current headers are as shown below:

| Library Header | Purpose |
| -------------- | ------- |
| c_utils_string.h | Provides dynamic strings. |
| c_utils_darr.h | Provides dynamic arrays. |
| c_utils_getline.h | Provides a getline utility to get user inputs similar to linenoise and readline. Supports UTF-8 characters. |

The collection is still small and new and there will be more tools provided.

You can test current tools with this command:

```bash
bash run_test.sh <TEST_NAME>
```

You can write "?" to <TEST_NAME> to see current test files and write one of their names without the .c suffix to test a library.

You can read the comments above definitions inside header files to see what are they and look inside tests/ to see how they can be used.
