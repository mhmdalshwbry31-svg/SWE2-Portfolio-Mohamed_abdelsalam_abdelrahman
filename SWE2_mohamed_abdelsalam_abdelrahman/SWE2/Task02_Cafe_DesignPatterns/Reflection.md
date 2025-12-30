# Reflection

## What I Learned
- How to combine multiple design patterns in a single system.
- The power of the Decorator pattern for extending behavior at runtime (e.g., adding milk).
- Managing memory ownership when using Decorators and Factories.

## Challenges
- Memory management was tricky; ensuring pointers are deleted exactly once (Decorator taking ownership helps).
- Implementing the Observer pattern to correctly notify all subscribers.
