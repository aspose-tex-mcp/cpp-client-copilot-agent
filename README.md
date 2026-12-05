# Aspose.TeX for C++ — GitHub Copilot Client Agent

Use GitHub Copilot Chat to explore Aspose.TeX for C++ with answers and examples grounded in your deployed MCP server's documentation and API tools.

This repository provides the **Aspose TeX C++ MCP** custom agent and VS Code client configuration. Deploy the MCP server separately, then connect this client to its HTTP endpoint.

[Setup and troubleshooting](docs/setup.md) · [Validate generated C++](examples/README.md)

## Project family

| Repository | Responsibility |
| --- | --- |
| [context-engine](https://github.com/aspose-core-mcp/context-engine) | Shared ingestion, indexing, retrieval and MCP infrastructure |
| [cpp-plugin](https://github.com/aspose-tex-mcp/cpp-plugin) | TeX C++ documentation/API extraction and retrieval configuration |
| [cpp-server](https://github.com/aspose-tex-mcp/cpp-server) | Deployment helpers combining pinned engine and plugin versions |
| `cpp-client-copilot-agent` (this project) | Custom Copilot agent and VS Code client configuration |

## Quick start

1. Deploy the MCP server and obtain its full HTTP endpoint and authentication requirements.
2. Open `tex-cpp-client-copilot-agent.code-workspace` in VS Code with GitHub Copilot Chat access.
3. Confirm the URL in `.vscode/mcp.json` matches your deployed endpoint (the default is local port 18082). Run **MCP: List Servers**, select **tex-cpp**, and start it.
4. Configure authentication as required by your deployment; see [setup](docs/setup.md#authentication).
5. Start a new Copilot chat and choose **Aspose TeX C++ MCP**.
6. Ask: **How do I convert LaTeX to PDF using Aspose.TeX for C++?**

The server identifier stays `tex-cpp` to match the agent and runner.

## What is included

- `.github/agents/aspose-tex-cpp-mcp.agent.md`: existing custom agent and tool selection.
- `.github/copilot-instructions.md`: existing evidence, C++ correctness and validation guidance.
- `.vscode/mcp.json`: HTTP connection configuration for the local TeX endpoint.
- `.vscode/settings.json`: workspace settings.
- `docs/setup.md`: connection setup, authentication and troubleshooting.
- `examples/`: pinned Windows C++ project, build script and starter.
- `showcase/`: C++ questions, Copilot/saved-answer runner, optional compilation and metrics.
- `tex-cpp-client-copilot-agent.code-workspace`: workspace entry point matching the project name.

The instruction and custom-agent files were preserved. The C++ build project and showcase runner are described below; .NET results are not reused as C++ evidence.

## Workflow and evidence

The agent uses MCP documentation and API tools, then inspects local project files and SDK headers when needed. Large saved responses should be read in bounded chunks. Local read, edit and execution tools operate under normal client permissions.

Documentation lookup, header inspection, compilation, execution and output validation are separate checks. A successful tool response does not prove generated code compiles. Actual tool availability, SDK version, compiler, inputs and permissions affect what the agent can verify.

## Compile generated examples

Use the [Windows C++ build project](examples/README.md) with restored Aspose.TeX.Cpp 26.11.0 packages and Visual Studio C++ Build Tools. Build the included starter or pass a complete generated source file. Execution is explicit with `-Run`.

## Showcase

See [showcase generation](showcase/README.md) for 19 TeX C++ questions, saved-answer replay, fresh Copilot CLI sessions, compilation and reports. Use the generated reports to assess your own runs; no Words results are reused as TeX evidence. Compilation does not execute programs or verify typesetting output.

Official sources: [TeX C++ documentation](https://docs.aspose.com/tex/cpp/), [conversion guide](https://docs.aspose.com/tex/cpp/conversion/) and [API reference](https://reference.aspose.com/tex/cpp/).

## Contributing

Include your VS Code version, selected model, SDK version, prompt and relevant diagnostics when reporting an issue. Remove credentials and private endpoint details from logs. Report server deployment or tool issues in the server repository.

## License

[MIT](LICENSE), copyright (c) 2001–2026 Aspose Pty Ltd. Preserve upstream SDK and example attribution when adding material to this project.
