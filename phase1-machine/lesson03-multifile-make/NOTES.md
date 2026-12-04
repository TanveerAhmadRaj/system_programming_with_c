# Lesson 03: Multi-file Programs, extern, static, Makefile

## Compiler vs Linker
- What does the compiler do? (hint: one .c file at a time)
- What does the linker do? (hint: the book binder)
- What does "undefined reference" mean, and who gives this error?
- What do -c and -o do?

## extern
- Difference between a declaration (promise) and a definition (real memory)
- What does `extern int cups;` mean?
- What happened when I wrote `int cups;` in both files? Why?
- Rule: many promises are OK, only ONE definition

## static
- What does `static` do to a function?
- What happened when chapter1.c tried to call boil_water()?
- When should I use static? (the question to ask myself)

## Makefile
- What is a Makefile? Why use it?
- What do target, dependencies and command mean? (use the tea example)
- How does make decide to rebuild something? (timestamps)
- Why do we use separate .o rules? (rebuild only what changed)
- What are clean, run and .PHONY for?
- Common mistakes I made: spaces instead of Tab, wrong folder, wrong file name