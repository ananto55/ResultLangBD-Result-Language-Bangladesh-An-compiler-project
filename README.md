# ResultLangBD Compiler

This project is a complete compiler for **ResultLangBD**, a custom domain-specific language (DSL) designed for processing university student results, specifically tailored to the grading system used in Bangladesh.

The compiler is built using `Flex` for lexical analysis and `Bison` for syntax analysis, with the backend logic for semantic analysis and interpretation written in `C`.

## 1. Language Specification (ResultLangBD)

ResultLangBD allows for the definition of students, their subjects with marks and credits, and the calculation and evaluation of their GPA.

### Program Structure
A program consists of one or more `student` blocks.

```
// Single-line comments are supported

student "Student Name" id "Student ID" {
    // Statements go here
}
```

### Key Constructs

**1. Student Block:**
Encapsulates all data for a single student.
- **Syntax:** `student "Name" id "ID" { ... }`
- **Example:** `student "Ananto" id "0242220005101258" { ... }`

**2. Scale Declaration:**
Specifies the grading scale. Currently, `UNIVERSITY` and `SCHOOL` are recognized.
- **Syntax:** `scale UNIVERSITY;`

**3. Subject Declaration:**
Defines a subject with its marks and credits.
- **Syntax:** `subject <CODE> marks <NUMBER> credits <NUMBER>;`
- **Example:** `subject CSE101 marks 85 credits 3;`

**4. GPA Calculation:**
A built-in function that triggers the GPA calculation based on all declared subjects for the current student.
- **Syntax:** `calculate_gpa;`

**5. Built-in Variables:**
After `calculate_gpa;` is called, the following read-only variables are available within the student's scope:
- `gpa`: The final calculated GPA (e.g., 3.75).
- `failed_subjects`: The number of subjects where the grade was a fail (marks < 40).

**6. Conditional Statements:**
Standard `if-else` blocks for decision-making.
- **Syntax:** `if (condition) { ... } else { ... }`
- **Example:**
  ```
  if (gpa > 3.5) {
      print "Result: Dean's List";
  }
  ```

**7. Print Statement:**
Prints values to the console. Arguments can be string literals or variables, separated by commas.
- **Syntax:** `print <arg1>, <arg2>, ...;`
- **Example:** `print "Final GPA:", gpa;`

### Sample Program

```
student "Sakib" id "0242220005101286" {
    scale UNIVERSITY;

    subject CSE101 marks 45 credits 3;
    subject MAT101 marks 38 credits 2;

    calculate_gpa;

    print "Student:", "Sakib";
    print "Failed Subjects:", failed_subjects;

    if (failed_subjects > 0) {
        print "Status: Backlog";
    }
}
```

## 2. Compiler Design

The compiler processes a `.resbd` source file in several stages:

1.  **Lexical Analysis (`lexer.l`):** The source code is read and broken down into a stream of tokens (keywords, identifiers, numbers, operators, etc.) by the Flex-generated lexer.

2.  **Syntax Analysis (`parser.y`):** The Bison-generated parser consumes the token stream and checks it against the language's grammar. As it recognizes grammar rules, it builds an **Abstract Syntax Tree (AST)**, which is an in-memory tree representation of the source code.

3.  **Semantic Analysis (`sema.c`):** The AST is traversed to check for semantic correctness. This stage populates a **Symbol Table** with data about students and their subjects. It performs checks such as:
    -   Ensuring subject marks are within the valid range (0-100).
    -   Ensuring credits are positive.
    -   Detecting duplicate subject declarations for a student.
    If any errors are found, compilation stops.

4.  **Interpretation (`eval.c`):** If semantic analysis is successful, the interpreter traverses the AST a final time. It uses the information stored in the Symbol Table to execute the program's logic:
    -   When `calculate_gpa` is encountered, it computes the GPA from the symbol table data and stores the result back as a `gpa` variable.
    -   It evaluates `if` conditions.
    -   It executes `print` statements, fetching the values of any variables from the symbol table.

## 3. Build and Run Instructions

### Prerequisites
You must have `flex`, `bison`, and a C compiler (`gcc` or `clang`) installed.

- **On macOS (using Homebrew):**
  ```sh
  brew install flex bison
  ```
- **On Debian/Ubuntu:**
  ```sh
  sudo apt-get update
  sudo apt-get install flex bison build-essential
  ```

### Building the Compiler
A `Makefile` is provided to automate the build process. Simply run `make` in the project root directory.

```sh
make
```
This will generate the lexer and parser source files, compile all `.c` files, and link them to create an executable named `resultc`.

To clean up all build files, run:
```sh
make clean
```

### Running the Compiler
To execute a ResultLangBD program, pass the path to the source file as a command-line argument to the `resultc` executable.

```sh
./resultc <path_to_source_file.resbd>
```

**Examples:**
The `examples/` directory contains sample programs.

- **To run a valid program:**
  ```sh
  ./resultc examples/example1.resbd
  ```
  **Expected Output:**
  ```
  Parsing completed successfully. AST was built.
  Starting semantic analysis...
  Semantic analysis finished.

  --- Starting Interpretation ---
  Student Name: Ananto
  Final GPA: 3.75
  Result: Dean's List
  --- Interpretation Finished ---
  ...
  ```

- **To see semantic error handling:**
  ```sh
  ./resultc examples/example3.resbd
  ```
  **Expected Output:**
  ```
  Parsing completed successfully. AST was built.
  Starting semantic analysis...
  Semantic Error (line 8): Marks for subject 'CSE101' must be between 0 and 100, but got 105.00.
  Semantic Error (line 11): Credits for subject 'MAT101' must be positive, but got 0.00.
  Semantic Error (line 15): Duplicate subject code 'PHY101' for the same student.
  Semantic analysis finished.

  Compilation stopped due to 3 semantic errors.
  ```
# ResultLangBD-Result-Language-Bangladesh-An-compiler-project
