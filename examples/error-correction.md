# TeX C++ error correction

## Missing headers or types

Inspect the installed TeX SDK header names and retrieve the exact C++ API signature. Do not mechanically adapt Words headers or invent an umbrella include. A forward declaration is insufficient when calling methods on a concrete device or option type.

## Constructor and overload errors

Verify TeXJob, TeXOptions, TeXConfig and the selected output device against the pinned SDK. Check System::SharedPtr ownership and UTF-16 string arguments. Replace repository-only helper functions with declarations in the standalone program.

## Runtime inputs versus compilation

A missing TeX input, font, LaTeX package or license is a runtime prerequisite. Compiling and linking does not establish that typesetting succeeds. The runner never executes generated programs.

## Repairs

Return the full corrected program and supporting online citations. Preserve the requested conversion and output format. The runner sends previous code, path-redacted compiler diagnostics and SDK-relative header names for repairs and records attempts in repair-log.md and results.json. Review diagnostics before publishing.

## Missing MCP evidence

Generation requires a successful tex-cpp tool call and a final answer. Report exhausted retries as failures; do not invent API evidence or report uncompiled code as passed.
