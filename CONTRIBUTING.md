# Contributing to nBCN_SQL

Thank you for your interest in contributing to nBCN_SQL! This document provides guidelines and information for contributors.

---

## Code of Conduct

This project follows the [Contributor Covenant Code of Conduct](https://www.contributor-covenant.org/version/2/1/code_of_conduct/). Please be respectful and inclusive in all interactions.

---

## How to Contribute

### Reporting Issues

- Use GitHub Issues for bug reports and feature requests
- Search existing issues before creating new ones
- Provide clear, descriptive titles and detailed descriptions
- Include steps to reproduce for bug reports
- Specify your FileMaker version and platform

### Development Setup

1. **Fork the repository**
   ```bash
   git clone https://github.com/your-username/nBCN_SQL_fmplugin.git
   cd nBCN_SQL_fmplugin
   ```

2. **Install dependencies**
   - Claris FileMaker Plugin SDK v22 (headers and libraries)
   - Xcode 12.4+ (for macOS)
   - Visual Studio 2017+ (for Windows)
   - CMake 3.22+ (for Linux)

3. **Build the plugin**
   - macOS: Open `nBCN_SQL_fmplugin.xcodeproj` in Xcode
   - Windows: Use the provided Visual Studio solution
   - Linux: Use CMake build system

### Making Changes

1. **Create a feature branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Follow coding standards**
   - Use C++17 features appropriately
   - Follow existing code style and naming conventions
   - Add comments for complex logic
   - Update documentation as needed

3. **Test your changes**
   - Test on multiple FileMaker versions if possible
   - Verify both desktop and server compatibility
   - Update or add test cases

4. **Commit your changes**
   ```bash
   git commit -m "feat: add your feature description"
   ```

### Pull Request Process

1. **Update documentation**
   - Update README.md if applicable
   - Update function documentation in code comments
   - Add examples for new features

2. **Submit a pull request**
   - Use a descriptive title
   - Link to relevant issues
   - Include screenshots for UI changes
   - Describe testing performed

3. **Code review**
   - Address reviewer feedback promptly
   - Keep discussions focused and constructive
   - Ensure CI/CD checks pass

---

## Coding Standards

### C++ Guidelines

- **Naming**: Use `PascalCase` for types, `camelCase` for variables, `snake_case` for functions
- **Constants**: Use `kConstantName` for compile-time constants
- **File naming**: Use `nBCN_SQL_ModuleName` pattern for source files
- **Headers**: Include necessary headers, use forward declarations when possible
- **Error handling**: Use appropriate FileMaker error codes, provide meaningful error messages

### FileMaker Plugin Specific

- **Function registration**: Use the established pattern in `nBCN_SQL_Registration.cpp`
- **Session safety**: All mutable state must be keyed by `ExprEnv::SessionID()`
- **Memory management**: Use RAII principles, avoid memory leaks
- **Error reporting**: Use `kPluginErrResult` constants for structured error details

### Documentation

- **Function comments**: Include purpose, parameters, and return values
- **README updates**: Document new features and breaking changes
- **Code examples**: Provide clear usage examples for new functions

---

## Testing

### Unit Testing

- Test individual functions in isolation
- Verify edge cases and error conditions
- Test with different data types and sizes

### Integration Testing

- Test plugin loading and unloading
- Verify function registration works correctly
- Test with real FileMaker databases

### Platform Testing

- Test on macOS (Intel and Apple Silicon)
- Test on Windows (32-bit and 64-bit)
- Test on Linux (x64 and ARM64)
- Test with FileMaker Pro and FileMaker Server

---

## Release Process

### Version Management

- Follow [Semantic Versioning](https://semver.org/)
- Update version in `nBCN_SQL.h` and `Info.plist`
- Update changelog in README.md

### Release Checklist

- [ ] All tests pass on all platforms
- [ ] Documentation is updated
- [ ] Version numbers are updated
- [ ] CHANGELOG.md is updated
- [ ] Release notes are prepared
- [ ] Code signing is verified (macOS)

---

## Community

### Getting Help

- Create an issue for questions or problems
- Check existing documentation and issues
- Join discussions in existing issues and pull requests

### Recognition

Contributors will be acknowledged in:
- README.md contributors section
- Release notes
- Code commit history (as per Git)

---

## License

By contributing to this project, you agree that your contributions will be licensed under the same MIT License as the project itself.

---

## Questions?

If you have questions about contributing, please:
- Check existing issues and documentation
- Create a new issue with the "question" label
- Contact the project maintainers

Thank you for contributing to nBCN_SQL!
