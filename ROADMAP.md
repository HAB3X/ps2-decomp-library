# Roadmap

## Grow it from every PS2 decomp we can find

Goal: a public, ready-made collection of the PS2's standard libraries for future decomps, so a new project can take
these functions instead of decompiling them again.

1. Search for every public PS2 decompilation (GitHub, GitLab, decomp.me, Discord-linked projects) and download each
   one, with its licence noted.
2. Compile each project's library C (Sony's runtime libraries, CRI ADX/Sofdec, libc, libgcc, network and HTTPS
   libraries) with the Sony compilers it was built with, and compare the results across games.
3. Keep every function that matches exactly in two or more games, with the compilers and flags that rebuild it.
   Prefer copies under the most permissive licence; ask authors where a licence is missing.
4. Group the functions by library and library version (Sony SDK releases differ), so a project can find the version
   its game links.
5. Make it build on its own: shared headers for the types the functions use, and a script that compiles each one
   and checks it against a reference.
6. When it's ready, make the repository public.
