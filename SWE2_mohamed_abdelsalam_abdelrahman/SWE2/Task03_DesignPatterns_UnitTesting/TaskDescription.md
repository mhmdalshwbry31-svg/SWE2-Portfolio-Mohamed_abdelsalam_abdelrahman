# Task 03: Design Patterns & Unit Testing

## Description
This task refactors the Cafe Design Patterns from Task 2 into separate header (`.h`) and implementation (`.cpp`) files.
It also introduces **Unit Testing** to verify the correctness of each pattern.

## Unit Testing Strategy
We implemented a simple custom testing framework using a `CHECK` function.
Tests cover:
- **Singleton**: Verifying the instance is identical.
- **Factory**: Verifying correct object creation and properties.
- **Builder**: Verifying state changes (extras).
- **Decorator**: Verifying cost and name modifications.
- **Observer**: Verifying message delivery to all subscribers.
