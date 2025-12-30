# Task 02: Cafe Design Patterns

## Description
This task demonstrates five major Design Patterns in a Cafe management context:
1. **Singleton**: Used for the `Logger` to ensure a single logging instance.
2. **Factory**: `BeverageFactory` creates `Coffee` or `Tea` objects without exposing instantiation logic.
3. **Builder**: `BeverageBuilder` allows constructing complex beverage orders with extras.
4. **Decorator**: `MilkDecorator` adds functionality (milk description and cost) to beverages dynamically.
5. **Observer**: `Customer` objects observe the `Cafe` and receive notifications about new drinks.
