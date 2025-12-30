# Reflection

## What I Learned
- Separation of Concerns: Splitting declaration (`.h`) from implementation (`.cpp`) makes code cleaner and compilation faster for large projects.
- Writing Unit Tests: How to isolate code and verify expected behavior automatically.
- Designing for Testability: Writing code (like the `Observer` interface) that allows easy mocking/checking (created `TestObserver`).

## Challenges
- Header Guards: Ensuring `cafe_patterns.h` is not included multiple times.
- Linker Errors: Correctly defining `Logger::instance` in the `.cpp` file to avoid multiple definition errors.
