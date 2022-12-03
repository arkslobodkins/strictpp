## 1. Doxygen documentation.

- Don't create Doxygen unless explicitly requested.
- When updating an implementation, automatically update any existing Doxygen affected by the changes to keep it
  accurate. No additional request is required.
- For Doxygen comments, use backticks for types (e.g., `std::string`), identifiers, and code expressions.
  Don't use them if they are used in mathematical formulas that are not expressions found in the code.
  For example, for function `auto interval_difference(int low, int high)`, a Doxygen comment describing
  closed interval [low, high] should not use backticks.
- Specifically, for @copydoc that refers to another function, don't use backticks.
- For regular comments with two slashes, never use backticks.
- Make sure each sentence ends with a period.
- All comments should be on a separate line than the code, either above or below the code. It cannot be on the left or
  right with respect to code.

## 2. Implementation based on existing code.

- When implementing new functionality, follow naming, style, and error handling conventions found in functions with
  similar names, similar function groups, the same file, and possibly the same directory. When implementing new
  functionality, take into account how it would scale across the library, especially how that would affect functionality
  related to containers, expression templates, and its usage in templated code.

## 3. Consistent library-specific syntax conventions.

- When initializing `Strict` values with user-defined literals, use the `auto var_name = literal` convention.
  For example, use `auto count = 1_sl;` or when using class conversion member functions, such `auto is_valid = s.sb()`.
- For most other use cases, specify the type of scalar types such as `Strict` or `Complex` explicitly.
- In templated code, use `strict_cast` for converting from one `Strict` type to another instead of
  `Strict{T(var_name.val())}`. Similarly, use `strict_cast` and `real_cast` to convert between different `Strict`
  and built-in types in generic contexts. For conversions between `Strict` and built-in type with the same underlying
  built-in types, use explicit conversion T{x}. In non-templated code, use member functions `sb(), sf()`, etc.
  An exception might be when converting between one `Strict` type to another built-in type. For example,
  `real_cast<float>(strict)` and `strict.sf().val()` are equally fine.
- In non-templated code, use aliases instead of directly specifying the type. For example, use
  `StrictLong`, `Strict32` instead of `Strict<long>` and `Strict<float>` respectively. Multiple consecutive
  function declarations with different `Strict` return types or multiple consecutive declarations with different
  `Strict` types is an exception. For example, conversion member functions in `strict_val.hpp`, or 5 consecutive
  class member declarations with different types, or 5 function parameters with different types. Template
  specializations that specialize `Strict` types can be excluded too. For example, `Strict<float128>` specialization in
  `strict_constants.hpp`.
- Scalar types that are constructed from the underlying type should use brace initialization (`Strict{1}` instead of
  `Strict(1)`). Or `StrictComplex{One<T>}` instead of `StrictComplex(One<T>)`.
- `StrictComplex<T>` should be preferred over `Complex<Strict<T>>`, unless necessary in generic code.
- Immutable arguments `StrictComplex<T>/Complex<Strict<T>>` in most cases should be passed by constant reference,
  `Strict<T>` by value, and in generic code where both parameter types are accepted, const reference should be used.

## 4. Use of specifiers.

- Use `constexpr` for functions that can be evaluated at compile time when their implementation and the supported
  language and library versions permit it. Use existing feature macros such as `CONSTEXPR_MATH_2023`,
  `CONSTEXPR_MATH_2026`, and `CONSTEXPR_COMPLEX_MATH_2026` when availability depends on library support.
- Use `consteval` only when the API must require constant evaluation.
- Apply `[[nodiscard]]` to classes defined outside namespace `detail`. Inside `detail`, apply it to classes
  representing values or results whose discarded instances would likely indicate a mistake, such as argument
  wrappers. Place the attribute on the class, not on constructors or other special members.
- For functions returning references, built-in types, or other return types without class-level `[[nodiscard]]`,
  use function-level `[[nodiscard]]` when discarding the result would likely indicate a mistake.
- Omit function-level `[[nodiscard]]` when the function returns a class with that attribute by value, or when
  discarding the result is normal usage. For example, assignment, increment/decrement, and compound assignment
  operators returning references should allow their results to be discarded.

## 5. Making changes.

- Questions asking for an assessment or discussing a possible change do not authorize edits. For example,
  "How about removing a comment on line 50?" requires a response only.
- Explicit requests to implement, change, or fix something authorize the corresponding edits, including requests
  phrased as questions such as "Can you implement this?".
- If I ask "What else can be improved?", try your best to find what can be improved, but if you think there's nothing
  to improve, then say it. There is no need to come up with something just to satisfy my question.

## 6. Spacing.

- Use two blank lines between class and function definitions, after opening and before closing a namespace,
  and after include blocks. Inside class definitions, follow the existing style. Short, tightly grouped type traits,
  concepts, and global variable definitions may use one or no blank lines.

## 7. Includes.

- Inside `Scalar` and `Common` directory, all includes should be direct and contain no redundant includes.
- Outside of `Scalar` and `Common` directory, instead of including individual headers in `Common` and `Scalar`, their
  umbrella
  headers should be included. Other includes must still be direct.

## 8. Use of const.

- Prefer `const` for local variables that are not modified. Allow exceptions when it interferes with moving,
  required interfaces, or clarity.
- Parameters passed by value should not use `const`.
- Non-owning views and proxy objects, such as `std::string_view` are exceptions to the rule,
  and can be passed either by const value or const reference if not modified.

## 9. Naming arguments.

- Use x naming for a general scalar argument and x, y for two general scalar arguments, regardless of their types.
  Prefer meaningful names when arguments have distinct roles, such as low, high, real, imag, p, rho, and theta.
-

## 10. Use of noexcept.

- In `Scalar` directory, use `noexcept` when function is guaranteed to not throw exceptions for all supported
  configurations. Conditional `noexcept` can be specified if condition is not too complex.
- In other directories, only use `noexcept` when it matters significantly, such as move constructors and assignments,
  or some other specific reasons.

## 11. Evaluate suggestions independently.

- Whenever I ask you to check something or challenge your approach, assess proposed changes critically and explain
  material objections before implementing them. Explain when the existing approach is preferable or the task is already
  complete. If neither approach is substantially better, weigh the pros and cons. If you're neutral between my solution
  and yours, say so and let my preferences take precedence.
