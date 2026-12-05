# TeX C++ build rules

- Use Aspose.TeX.Cpp 26.11.0 and CodePorting.Translator.Cs2Cpp.Framework 26.11.0, Windows x64, C++17 and MSVC v142.
- Return a complete standalone program with int main(), verified includes and all helper declarations.
- Use tex-cpp MCP evidence for TeX APIs. Never substitute Words, .NET or Java APIs.
- Confirm exact SDK-relative headers; namespaces do not determine filenames. Include concrete types, devices, options and enums that are used.
- Verify TeXJob constructors, device and save-option compatibility, working directories, streams and ownership before generating a conversion.
- Explain required .tex files, fonts, packages and licenses. Do not assume an external TeX distribution or arbitrary LaTeX package is supported.
- The runner compiles and links only. Never claim typesetting or output validation from compilation.
- Preserve the requested behavior and retrieved citations during repairs. Do not replace functionality with an empty main or prose merely to pass.
- Read [error correction](error-correction.md). Compiler feedback and SDK-relative header names may be sent to Copilot; do not send licenses or SDK header contents.
