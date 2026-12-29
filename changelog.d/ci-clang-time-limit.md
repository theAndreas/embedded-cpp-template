patch

- **`ci.yml`:** the job of the host tests by clang may take 30 minutes, not 15, as those in C++20
  may.

On the update: a project that changed this limit itself may get a conflict there, and keeps the
higher value.
