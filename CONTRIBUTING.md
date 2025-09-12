# Contributing to CAD Tools

Thank you for your interest in contributing to CAD Tools! This document provides guidelines for contributing to the project.

## Development Setup

1. **Prerequisites**:

   - C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
   - CMake 3.20+
   - LLVM 15+ (optional, for JIT features)
   - OpenGL development libraries (for viewer)

2. **Building**:

   ```bash
   git clone <repository-url>
   cd cad-tools
   mkdir build && cd build
   cmake .. -DCMAKE_BUILD_TYPE=Debug
   make -j
   ```

3. **Running Tests**:
   ```bash
   ctest --output-on-failure
   ```

## Code Style

- Follow the existing code style defined in `.clang-format`
- Use meaningful variable and function names
- Add comments for complex algorithms
- Keep functions focused and reasonably sized

## Submitting Changes

1. **Fork** the repository
2. **Create** a feature branch: `git checkout -b feature/amazing-feature`
3. **Commit** your changes: `git commit -m 'Add amazing feature'`
4. **Run** tests and ensure they pass
5. **Format** code: `./scripts/format.sh`
6. **Push** to your fork: `git push origin feature/amazing-feature`
7. **Submit** a Pull Request

## Pull Request Guidelines

- Include a clear description of the changes
- Reference any related issues
- Ensure all tests pass
- Add tests for new functionality
- Update documentation as needed

## Bug Reports

When reporting bugs, please include:

- Operating system and version
- Compiler version
- Steps to reproduce
- Expected vs actual behavior
- Any relevant error messages

## Feature Requests

- Check existing issues first
- Provide a clear use case
- Discuss implementation approach
- Consider performance implications

## Code of Conduct

- Be respectful and inclusive
- Focus on constructive feedback
- Help maintain a welcoming environment
- Report unacceptable behavior to maintainers
