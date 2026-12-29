# Repository Guidelines

## Project Scope and Authorship

Noma stands for No Manual Authoring. Humans describe the intended behavior, AI writes Noma source code, and machines execute it. When proposing a language feature, describe the input, expected result, and failure cases. Have an AI generate any Noma examples or test fixtures. If an example is wrong, clarify the intent and regenerate it.

## Project Structure

The repository has no implementation, tests, or assets yet. As the project grows, use the following suggested layout unless the chosen toolchain has its own conventions.

- `src/` for the language implementation.
- `tests/` for automated tests and `tests/fixtures/` for sample inputs and expected outputs.
- `docs/` for language design decisions and examples of user intent.

## Development and Testing

No build, run, or test commands are configured. Use these Git checks from the repository root before submitting changes.

- `git status --short` lists changed and untracked files.
- `git diff --cached` shows the exact changes staged for commit.
- `git diff --cached --check` flags whitespace errors and conflict markers in staged changes.

When introducing the first executable component, document its prerequisites and exact build, run, and test commands in `README.md`. No test framework or coverage threshold has been selected. Name tests after observable behavior, such as `rejects_missing_operand`, and cover both valid and invalid input.

## Style and Naming

Use descriptive Markdown headings and backticks for paths and commands. Follow the implementation language's standard formatter for indentation and spacing once a language is chosen. Document any formatter or linter alongside the build commands.

## Commits and Pull Requests

There is no commit history yet. Start with short, imperative subjects such as `Define Noma authorship rules`. In each pull request, explain the intended behavior, list the checks you ran and their results, and link related issues when available.
