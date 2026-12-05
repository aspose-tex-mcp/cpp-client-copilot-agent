# Aspose.TeX C++ Copilot showcase runs

Run questions in fresh Copilot CLI sessions, or replay a saved Markdown answer. Optional compilation first tests each C++ fence unchanged. If it has no entry point, the checker tries an empty `main()` for declarations, then wraps executable statements in `main()` with unconditional includes kept outside. A continuation fence can reuse the preceding successfully wrapped snippet from the same answer. Every attempted strategy and compiler diagnostic is retained in `results.json`; successful harness code replaces the partial fence in `showcase.md` with an explicit harness label. The original response remains in `results.json`. Original answers, headers and API calls remain unchanged.

Programs are never executed by the runner. A compilation pass confirms compilation and linking only, not document conversion or output correctness. An unsuccessful fragment may require missing context; review its diagnostics before concluding that the API example is wrong. Conditional preprocessor blocks are not automatically moved into a statement harness.

Run all commands below from the repository root, not from `showcase/runs`:

```powershell
python showcase/scripts/run_copilot.py --run preview --all --dry-run
# Replay an existing answer without calling a model:
python showcase/scripts/run_copilot.py --run replay-01 --query-id pdf-01 --answer-file path/to/answer.md --verify-code --packages examples/build-project/packages
# Generate one answer using an authenticated Copilot CLI and configured MCP URL:
python showcase/scripts/run_copilot.py --run tex-smoke-01 --query-id pdf-01
# Generate all selected questions and compile:
python showcase/scripts/run_copilot.py --run tex-full-01 --all --verify-code --packages examples/build-project/packages
```

Install/authenticate Copilot CLI separately for live generation. Availability, authentication and model access depend on your local environment; evaluate actual TeX run reports. MCP tools are allowed; shell and write tools are denied during generation. This means saved-response shell inspection cannot run in this mode; review warnings and narrow questions if evidence is truncated. The existing instruction and agent files are copied unchanged into temporary workspaces. If the CLI exits unsuccessfully, returns no final answer, records no successful `tex-cpp` tool call, or still omits `main()` after its format retry, the runner starts a fresh CLI session and retries up to two times by default. Set `--generation-retries 0` to disable these retries (the accepted range is 0–5). Each response/timeout and its retry reason is retained in `generation_attempts` in `results.json`.

Questions marked `"example_required": true` in [questions.json](../inputs/questions.json) also use this retry budget when a valid response contains no recognized C++ fence. Only the retry prompt asks again for an example and includes matching SDK-relative header paths found from names in the previous answer, when `--packages` is supplied. Header paths are evidence that files exist, not proof of API compatibility. If no retry produces an example, the first usable prose answer is retained and the report displays an example warning. Conceptual and unmarked questions, saved-answer replays, and answers already containing C++ code do not trigger this retry. Add the flag to other questions when an example is appropriate; do not use it to imply an unsupported feature must have code.

Compilation requires Windows C++ Build Tools, the v142 toolset and restored SDK packages 26.11.0; see [examples](../../examples/README.md). No automatic SDK download occurs in the runner. Reports record compile success separately from generation. Missing tools/SDKs are unavailable verification, not passes; no-code answers are not compile passes. Use a new run name for every attempt; existing runs are not overwritten. Compiler-feedback repairs are bounded by --repair-attempts (default 2, configurable 0–5). Generation retries use fresh sessions; resuming an existing CLI session is not implemented.

Outputs under `showcase/runs/<name>/`: `showcase.md`, `metrics.md`, `repair-log.md`, and `results.json`. Review/redact reports before publishing; diagnostics can contain local paths or source details. Generated runs are Git-ignored. The runner does not publish reports or include .NET showcase results as C++ evidence.

```powershell
python -B -m unittest discover -s showcase/scripts -p 'test_*.py'
```

## TeX question set

[questions.json](../inputs/questions.json) contains 19 questions. Generate and review actual TeX reports before publication. No published result counts are asserted here.

## Recheck an existing run

No Copilot or MCP calls are made. Previous reports are backed up inside the run folder before compilation results are updated. Replace `tex-full-01` with an existing run name. Use the directory containing the restored SDK packages:

```powershell
python showcase/scripts/recheck_run.py --run tex-full-01 --packages examples/build-project/packages --workers 2
```

To test a successful harness yourself, copy its full code into `examples/src/main.cpp`, then use `examples/build-project/build.ps1` with the same `-PackagesDirectory`. Runtime testing additionally needs the input files, license and output checks required by that example.

## Complete programs in generated reports

The runner adds a per-question requirement for one standalone C++17 program with verified headers and `int main()`. It retries generation once if a C++ fence omits an entry point. Generation attempts and format warnings are saved in `results.json`. Instruction and agent files are unchanged.

The report displays the complete compiled source when the checker supplied a harness. An incomplete fragment without a successful harness is flagged rather than displayed as a runnable program; its original text remains in the JSON results. `--verify-code` compiles and links through the local checker. Copilot shell access remains disabled and programs are not executed. A pass is not a runtime or output validation result.

## Compiler-feedback repairs

New runs load examples/cpp-build-rules.instructions.md and examples/error-correction.md explicitly. Existing SDK header paths are supplied as generation evidence. With --verify-code, compiler errors are returned to Copilot for up to two repair attempts by default; --repair-attempts sets the limit (0–5). The previous answer and compiler errors have local paths removed; selected SDK header names are relative to the include directory. Runtime execution remains disabled. Failed generation no longer stops the remaining questions.

```powershell
python showcase/scripts/run_copilot.py --run tex-full-03 --all --verify-code --packages examples/build-project/packages --repair-attempts 2 --timeout 600
```

repair-log.md records sanitized feedback and final statuses; results.json retains every returned generation attempt and its compiler result. Earlier run folders are not changed. recheck_run.py only recompiles saved answers; it does not request model repairs. A repair pass must still be reviewed for requested behavior and evidence. Compilation alone cannot prove that the answer is correct or that a document operation works.

## Product support review

The current input contains 19 questions retained because the earlier TeX evaluation included C++ code examples for them. The [conversion guide](https://docs.aspose.com/tex/cpp/conversion/) and C++ API reference provide product evidence. Code presence and compilation do not establish runtime correctness. Verify the pinned SDK and current MCP responses when running this checkout.
