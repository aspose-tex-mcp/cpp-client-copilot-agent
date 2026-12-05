# C++ answer showcase

Runtime execution: **Not checked**. Answers were generated in Copilot CLI sessions.

## Questions

- [How to configure a Plain TeX job?](#getting-started-02)
- [How to convert a LaTeX file to PDF?](#pdf-01)
- [How to write PDF output to a stream?](#pdf-03)
- [How to configure PDF save options?](#pdf-04)
- [How to set PNG output resolution?](#images-04)
- [How to convert a LaTeX file to XPS?](#xps-01)
- [How to write XPS output to a stream?](#xps-02)
- [How to set input and output directories?](#working-directories-01)
- [How to set a custom job name?](#terminal-03)
- [How to create a custom TeX format?](#custom-formats-01)
- [How to supply missing LaTeX packages?](#latex-03)
- [How to convert LaTeX to BMP?](#latex-to-image-04)
- [How to convert LaTeX to SVG?](#latex-to-image-05)
- [How to ignore missing packages?](#tex-options-04)
- [How to avoid building ligatures?](#tex-options-05)
- [How to repeat the job?](#tex-options-06)
- [How to turn graphics to raster images?](#tex-options-08)
- [How to subset fonts?](#tex-options-09)
- [How to check and repair a LaTeX file?](#latex-repair-01)

## getting-started-02

How to configure a Plain TeX job?

Origin: copilot-cli. Compilation: passed.

Use [`TeXConfig::ObjectTeX()`](https://reference.aspose.com/tex/cpp/aspose.tex/texconfig/objecttex/) with no format provider: it loads the default ObjectTeX format, essentially Plain TeX. Configure working directories and run a [`TeXJob`](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/texjob/); this example produces XPS.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "system\smart_ptr.h"
#include "Aspose.TeX.Cpp\TeXConfig.h"
#include "Aspose.TeX.Cpp\TeXOptions.h"
#include "Aspose.TeX.Cpp\TeXJob.h"
#include "Aspose.TeX.Cpp\IO\InputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp\IO\OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp\Presentation\Xps\XpsDevice.h"

int main()
{
    std::filesystem::create_directories("plain-output");

    std::ofstream input("plain-job.tex", std::ios::binary);
    input << "Hello from Plain TeX!\\par\n"
             "A formula: $a^2+b^2=c^2$.\n"
             "\\bye\n";
    input.close();
    if (!input) {
        std::cerr << "Could not write plain-job.tex\n";
        return 1;
    }

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::ObjectTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::InputFileSystemDirectory>(u"."));
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(
            u".\\plain-output"));
    options->set_JobName(u"plain-job");

    auto device = System::MakeObject<Aspose::TeX::Presentation::Xps::XpsDevice>();
    auto job = System::MakeObject<Aspose::TeX::TeXJob>(
        u".\\plain-job.tex", device, options);
    auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the terminal and transcript for diagnostics.\n";
    return 0;
}
```

The program overwrites `plain-job.tex`; output files in `plain-output` may also be overwritten. XPS is the [default save format](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_saveoptions/). This sample requires no external packages or services. For other documents, supply their required fonts and dependencies; do not assume arbitrary packages are supported. Without a license, output has evaluation limitations; see [licensing](https://docs.aspose.com/tex/cpp/licensing/).

The MCP reference resolves to **latest-stable**, not specifically 26.11.0.

## pdf-01

How to convert a LaTeX file to PDF?

Origin: copilot-cli. Compilation: passed.

Use ObjectLaTeX with `PdfDevice` and `PdfSaveOptions`, as in the [Aspose.TeX conversion guide](https://docs.aspose.com/tex/cpp/latex-to-pdf/). Create `C:\tex-input` and `C:\tex-output` first; the program creates a sample input if `hello.tex` is absent.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include <Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <system/smart_ptr.h>

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    const fs::path input = LR"(C:\tex-input\hello.tex)";
    const fs::path output = LR"(C:\tex-output\hello.pdf)";

    if (!fs::is_directory(input.parent_path()) ||
        !fs::is_directory(output.parent_path())) {
        std::cerr << "Create C:\\tex-input and C:\\tex-output first.\n";
        return 1;
    }
    if (fs::exists(output)) {
        std::cerr << "Output PDF already exists; refusing to overwrite it.\n";
        return 1;
    }
    if (!fs::exists(input)) {
        std::ofstream sample(input);
        sample << "\\documentclass{article}\n"
                  "\\begin{document}\n"
                  "Hello, LaTeX!\n"
                  "\\end{document}\n";
        sample.close();
        if (!sample) {
            std::cerr << "Could not write the sample input.\n";
            return 1;
        }
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<InputFileSystemDirectory>(u"C:\\tex-input"));
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"C:\\tex-output"));
    options->set_SaveOptions(System::MakeObject<PdfSaveOptions>());

    auto job = System::MakeObject<TeXJob>(
        u"C:\\tex-input\\hello.tex", System::MakeObject<PdfDevice>(), options);
    const auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the terminal output and hello.log for diagnostics.\n";
}
```

Replace `hello.tex` with your document. The PDF goes to `C:\tex-output\hello.pdf`; auxiliary files there may be overwritten. Required external graphics, fonts and packages must be accessible to the engine; unsupported packages may need a configured required-input directory. See the [input guidance](https://docs.aspose.com/tex/cpp/latex-to-pdf/).

This targets the requested Windows x64, MSVC v142 and 26.11.0 packages; the MCP reference resolved to **latest-stable**, not a separately verified 26.11.0 reference. Without a license, output is limited to four watermarked pages; see [licensing](https://docs.aspose.com/tex/cpp/licensing/).

## pdf-03

How to write PDF output to a stream?

Origin: copilot-cli. Compilation: passed.

Pass a writable `System::IO::Stream` to `PdfDevice`; the PDF is written to that stream. This standalone example writes it to `output.pdf` and expects `input.tex` in the program’s working directory:

```cpp
#include <system/io/file.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>

int main()
{
    System::SharedPtr<System::IO::Stream> pdfStream =
        System::IO::File::Open(u"output.pdf", System::IO::FileMode::Create);

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"."));
    options->set_SaveOptions(
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfSaveOptions>());

    auto device =
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfDevice>(pdfStream);
    System::MakeObject<Aspose::TeX::TeXJob>(u"input.tex", device, options)->Run();

    return 0;
}
```

The `PdfDevice(stream)` overload targets the supplied stream; the PDF guide shows this pattern with a file-backed stream. The output working directory is for TeX’s auxiliary files. [PDF output guide](https://docs.aspose.com/tex/cpp/latex-to-pdf/) · [PdfDevice constructor](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.pdf/pdfdevice/pdfdevice/) · [TeXJob constructors](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/texjob/)

Provide any additional input files, fonts, or packages your document needs. Aspose.TeX includes certain LaTeX packages; other dependencies may need to be supplied through the required input directory. A license is needed for unrestricted use; evaluation is available with limitations. [FAQ](https://docs.aspose.com/tex/cpp/faq/)

## pdf-04

How to configure PDF save options?

Origin: copilot-cli. Compilation: passed.

Create `PdfSaveOptions`, set its PDF-specific and inherited `SaveOptions` properties, then attach it to `TeXOptions` with `set_SaveOptions`. `PdfDevice` handles PDF output; `PdfSaveOptions` controls rendering details such as JPEG quality, while inherited options include font subsetting. [PdfSaveOptions](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.pdf/pdfsaveoptions/) · [set_SaveOptions](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_saveoptions/) · [JPEG quality](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.pdf/pdfsaveoptions/set_jpegqualitylevel/) · [font subsetting](https://reference.aspose.com/tex/cpp/aspose.tex.presentation/saveoptions/set_subsetfonts/)

```cpp
#include <fstream>
#include <stdexcept>

#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "system/smart_ptr.h"

int main()
{
    // Create a minimal input document in the current working directory.
    std::ofstream sample("pdf-options-demo.tex", std::ios::binary | std::ios::trunc);
    if (!sample)
        throw std::runtime_error("Could not create the sample TeX file.");

    sample << R"(\documentclass{article}
\begin{document}
Hello from Aspose.TeX.
\end{document}
)";
    sample.close();
    if (sample.fail())
        throw std::runtime_error("Could not finish writing the sample TeX file.");

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());

    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"."));

    auto pdfOptions =
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfSaveOptions>();
    pdfOptions->set_JpegQualityLevel(90);
    pdfOptions->set_SubsetFonts(true);
    options->set_SaveOptions(pdfOptions);

    auto device =
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfDevice>();
    System::MakeObject<Aspose::TeX::TeXJob>(
        u"pdf-options-demo.tex", device, options)->Run();

    return 0;
}
```

The program writes `pdf-options-demo.tex` and, using the default `PdfDevice` output behavior, produces the PDF in the current working directory. [PdfDevice](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.pdf/pdfdevice/) · [TeXJob](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/) The sample uses ObjectLaTeX and needs no external service; use your installed SDK and license configuration as required. The MCP reference index exposed `latest-stable`, not a version-specific 26.11.0 snapshot, so it did not confirm that exact release’s signatures.

## images-04

How to set PNG output resolution?

Origin: copilot-cli. Compilation: passed.

Set the resolution on `PngSaveOptions` before running the job: `set_Resolution(300.0f)` requests 300 dpi. Aspose’s [C++ image guide](https://docs.aspose.com/tex/cpp/latex-to-image/) uses `PngSaveOptions` for PNG resolution; see also the [`set_Resolution` API](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.image/imagesaveoptions/set_resolution/).

```cpp
#include <fstream>
#include <stdexcept>

#include <system/smart_ptr.h>
#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Image/ImageDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Image/PngSaveOptions.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"

int main()
{
    std::ofstream texFile("resolution-sample.tex", std::ios::binary);
    if (!texFile)
        throw std::runtime_error("Could not create the sample TeX file.");

    texFile << "\\documentclass{article}\n"
               "\\begin{document}\n"
               "PNG resolution sample.\n"
               "\\end{document}\n";
    texFile.close();

    if (!texFile)
        throw std::runtime_error("Could not write the sample TeX file.");

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());

    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"."));

    auto pngOptions =
        System::MakeObject<Aspose::TeX::Presentation::Image::PngSaveOptions>();
    pngOptions->set_Resolution(300.0f);
    options->set_SaveOptions(pngOptions);

    System::MakeObject<Aspose::TeX::TeXJob>(
        u"resolution-sample.tex",
        System::MakeObject<Aspose::TeX::Presentation::Image::ImageDevice>(),
        options)->Run();

    return 0;
}
```

The sample creates its own simple `.tex` input and writes output to the current directory. For unrestricted use, provide a valid Aspose.TeX license; no external service or additional input files are needed for this sample. The [PNG conversion guide](https://docs.aspose.com/tex/cpp/latex-to-image/) documents the `ImageDevice`/`TeXJob` conversion flow.

## xps-01

How to convert a LaTeX file to XPS?

Origin: copilot-cli. Compilation: passed.

Use `ObjectLaTeX` options with an `XpsDevice`; XPS is the default save format. See the [conversion guide](https://docs.aspose.com/tex/cpp/latex-to-xps/) and [device constructor](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.xps/xpsdevice/xpsdevice/).

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Xps/XpsDevice.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "system/smart_ptr.h"

int main()
{
    namespace fs = std::filesystem;

    if (!fs::exists("sample.tex"))
    {
        std::ofstream input("sample.tex");
        input << "\\documentclass{article}\n"
                 "\\begin{document}\n"
                 "Hello, XPS!\n"
                 "\\end{document}\n";
        input.close();
        if (!input)
        {
            std::cerr << "Could not write sample.tex\n";
            return 1;
        }
    }

    fs::create_directories("output");
    if (fs::exists("output\\sample.xps"))
    {
        std::cerr << "output\\sample.xps already exists; refusing to overwrite it.\n";
        return 1;
    }

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::InputFileSystemDirectory>(u"."));
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u".\\output"));

    auto job = System::MakeObject<Aspose::TeX::TeXJob>(
        u"sample.tex",
        System::MakeObject<Aspose::TeX::Presentation::Xps::XpsDevice>(),
        options);
    const auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the terminal output and output\\sample.log.\n";
    return static_cast<int>(result);
}
```

The program creates `sample.tex` only if absent, then writes `output\sample.xps`; other job files in `output` may be overwritten. Replace `sample.tex` with your own input as needed. Supply required external files, fonts and packages; packages beyond bundled support may need a [required input directory](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_requiredinputdirectory/). An unlicensed run has [evaluation limits](https://docs.aspose.com/tex/cpp/licensing/).

## xps-02

How to write XPS output to a stream?

Origin: copilot-cli. Compilation: passed.

Pass a stream to [`XpsDevice`](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.xps/xpsdevice/xpsdevice/). This follows the [LaTeX-to-XPS guide](https://docs.aspose.com/tex/cpp/latex-to-xps/) and removes the unavailable `filemode.h` include.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Xps/XpsDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Xps/XpsSaveOptions.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "system/io/file.h"

int main()
{
    std::filesystem::create_directories("output");

    {
        std::ofstream input("sample.tex", std::ios::binary);
        if (!input)
        {
            std::cerr << "Could not create sample.tex\n";
            return 1;
        }

        input << "\\documentclass{article}\n"
                 "\\begin{document}\n"
                 "Hello, XPS stream!\n"
                 "\\end{document}\n";
        if (!input)
        {
            std::cerr << "Could not write sample.tex\n";
            return 1;
        }
    }

    System::SharedPtr<System::IO::Stream> xpsStream =
        System::IO::File::Open(u"xps-output.xps", System::IO::FileMode::Create);

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"output"));
    options->set_SaveOptions(
        System::MakeObject<Aspose::TeX::Presentation::Xps::XpsSaveOptions>());

    auto device =
        System::MakeObject<Aspose::TeX::Presentation::Xps::XpsDevice>(xpsStream);
    System::MakeObject<Aspose::TeX::TeXJob>(u"sample.tex", device, options)->Run();
    return 0;
}
```

The program replaces `sample.tex` and `xps-output.xps`; auxiliary files go in `output`. It uses Object LaTeX’s basic document class, with no external packages or services. An unlicensed run has [evaluation limits](https://docs.aspose.com/tex/cpp/licensing/).

The MCP reference resolves to `latest-stable`; the exact 26.11.0 `FileMode` declaration could not be independently inspected.

Compiler-feedback repair requests: 1. See repair-log.md and results.json for attempt history.

## working-directories-01

How to set input and output directories?

Origin: copilot-cli. Compilation: passed.

Set `InputWorkingDirectory` and `OutputWorkingDirectory` on `TeXOptions` using filesystem directory objects. See the [input](https://docs.aspose.com/tex/cpp/aspose-tex-input/) and [output](https://docs.aspose.com/tex/cpp/aspose-tex-output/) guides.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include <system/smart_ptr.h>
#include <Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    fs::create_directories("input");
    fs::create_directories("output");

    if (!fs::exists("input\\hello.tex"))
    {
        std::ofstream sample("input\\hello.tex");
        sample.exceptions(std::ios::failbit | std::ios::badbit);
        sample << "\\documentclass{article}\n"
                  "\\begin{document}\n"
                  "Hello, world!\n"
                  "\\end{document}\n";
        sample.close();
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<InputFileSystemDirectory>(u"input"));
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"output"));
    options->set_SaveOptions(System::MakeObject<PdfSaveOptions>());

    auto job = System::MakeObject<TeXJob>(
        u"input\\hello.tex", System::MakeObject<PdfDevice>(), options);
    auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << "; inspect output\\hello.log for details.\n";
}
```

Paths are relative to the process working directory. The program preserves an existing `input\hello.tex`; output files may be overwritten. The sample uses basic LaTeX; other documents may require additional fonts or packages. The [PDF guide](https://docs.aspose.com/tex/cpp/latex-to-pdf/) describes the device and output.

Without a license, [evaluation limits](https://docs.aspose.com/tex/cpp/licensing/) apply. API documentation was available for latest-stable only, not specifically 26.11.0.

## terminal-03

How to set a custom job name?

Origin: copilot-cli. Compilation: passed.

Call [`set_JobName`](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_jobname/) before running the job. It overrides the input filename’s default job name; output files use the custom name ([guide](https://docs.aspose.com/tex/cpp/other-options/)).

```cpp
#include <fstream>
#include <iostream>

#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <system/smart_ptr.h>

int main()
{
    {
        std::ofstream input("job-name-input.tex");
        input << "\\documentclass{article}\n"
                 "\\begin{document}\n"
                 "Hello, world!\n"
                 "\\end{document}\n";
        input.close();
        if (!input) {
            std::cerr << "Could not write job-name-input.tex\n";
            return 1;
        }
    }

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_JobName(u"my-job-name");
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"."));
    options->set_SaveOptions(
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfSaveOptions>());

    auto job = System::MakeObject<Aspose::TeX::TeXJob>(
        u"job-name-input.tex",
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfDevice>(),
        options);
    const int result = static_cast<int>(job->Run());
    std::cout << "TeX job result: " << result << '\n';
    return result <= 1 ? 0 : 1;
}
```

The program writes `job-name-input.tex` and produces `my-job-name.pdf` and related output in the current directory; existing files with those names may be overwritten. It uses basic LaTeX without external packages or services. An unlicensed installation runs with [evaluation limitations](https://docs.aspose.com/tex/cpp/faq/).

## custom-formats-01

How to create a custom TeX format?

Origin: copilot-cli. Compilation: passed.

Use [`TeXJob::CreateFormat`](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/createformat/) with the [INITEX configuration](https://reference.aspose.com/tex/cpp/aspose.tex/texconfig/get_objectinitex/). The format is a binary dump of the engine state ([guide](https://docs.aspose.com/tex/cpp/other-tex-formats/)).

```cpp
#include <Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <system/smart_ptr.h>

#include <filesystem>
#include <fstream>
#include <iostream>

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;

    const fs::path directory = "custom_format_example";
    if (!fs::create_directory(directory))
    {
        std::cerr << "Directory already exists; choose a fresh directory.\n";
        return 1;
    }

    std::ofstream source(directory / "customtex.tex");
    source << "\\def\\greeting{Hello from my format!}\n"
              "\\dump\n";
    source.close();
    if (!source)
    {
        std::cerr << "Could not write the format source.\n";
        return 1;
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectIniTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<InputFileSystemDirectory>(u"custom_format_example"));
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"custom_format_example"));
    options->set_SearchCurrentDirectory(false);

    TeXJob::CreateFormat(u"customtex", options);

    if (!fs::exists(directory / "customtex.fmt"))
    {
        std::cerr << "Format file was not created; inspect the TeX log.\n";
        return 1;
    }
    std::cout << "Created custom_format_example\\customtex.fmt\n";
    return 0;
}
```

The example creates a minimal format, not a complete Plain TeX or LaTeX format; it needs no external packages or fonts for its source. It refuses to reuse an existing output directory. Apply an Aspose license as appropriate; otherwise evaluation restrictions may apply. To use the resulting format later, load it with a [`FormatProvider`](https://reference.aspose.com/tex/cpp/aspose.tex.resourceproviders/formatprovider/) and `TeXConfig::ObjectTeX(provider)`.

## latex-03

How to supply missing LaTeX packages?

Origin: copilot-cli. Compilation: passed.

Set [`RequiredInputDirectory`](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_requiredinputdirectory/) to a directory containing the missing package files and their dependencies. Aspose’s [C++ guide](https://docs.aspose.com/tex/cpp/latex-to-pdf/) says dependencies may be organized in subdirectories; use `InputWorkingDirectory` separately for document assets.

This example creates a small `.tex` file and a custom `.sty` package, then typesets to PDF. It refuses to overwrite an existing `tex-package-demo` directory.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include <system/object.h>
#include <system/smart_ptr.h>
#include <Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>

void write_file(const std::filesystem::path& path, const char* content)
{
    std::ofstream file;
    file.exceptions(std::ios::failbit | std::ios::badbit);
    file.open(path);
    file << content;
    file.close();
}

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    if (!fs::create_directory("tex-package-demo")) {
        std::cerr << "tex-package-demo already exists; refusing to overwrite it.\n";
        return 1;
    }

    fs::create_directory("tex-package-demo\\input");
    fs::create_directory("tex-package-demo\\packages");
    fs::create_directory("tex-package-demo\\output");

    write_file("tex-package-demo\\input\\example.tex",
        "\\documentclass{article}\n"
        "\\usepackage{demopackage}\n"
        "\\begin{document}\n"
        "\\demomessage\n"
        "\\end{document}\n");

    write_file("tex-package-demo\\packages\\demopackage.sty",
        "\\ProvidesPackage{demopackage}\n"
        "\\newcommand{\\demomessage}{Hello from a supplied package.}\n"
        "\\endinput\n");

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<InputFileSystemDirectory>(u"tex-package-demo\\input"));
    options->set_RequiredInputDirectory(
        System::MakeObject<InputFileSystemDirectory>(u"tex-package-demo\\packages"));
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"tex-package-demo\\output"));
    options->set_SaveOptions(System::MakeObject<PdfSaveOptions>());

    auto job = System::MakeObject<TeXJob>(
        u"tex-package-demo\\input\\example.tex",
        System::MakeObject<PdfDevice>(), options);
    auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the terminal and output log for errors.\n";
    return 0;
}
```

For real documents, supply the package’s required files and fonts under the package directory; file availability does **not** guarantee compatibility with every package. No external service or TeX distribution is required for this sample. An Aspose license removes evaluation limitations.

The MCP reference exposes **latest-stable**, not a version-specific 26.11.0 reference, so exact version compatibility remains unconfirmed. The program reports the job result but does not interpret it as a process exit status; inspect the log for typesetting errors.

## latex-to-image-04

How to convert LaTeX to BMP?

Origin: copilot-cli. Compilation: no_code.

Aspose.TeX converts LaTeX to BMP by setting `BmpSaveOptions` on `TeXOptions` and running a `TeXJob` with an `ImageDevice`. The [LaTeX-to-image guide](https://docs.aspose.com/tex/cpp/latex-to-image/) documents the BMP option; the [BMP options](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.image/bmpsaveoptions/) and [ImageDevice](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.image/imagedevice/) references confirm those types.

I can’t provide the requested compile-ready C++ file without guessing: the MCP index resolved to `latest-stable`, not 26.11.0, and the SDK headers aren’t available here to verify the exact `BmpSaveOptions` and `ImageDevice` include paths. The verified workflow uses `TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX())`, `set_SaveOptions(...)`, and a `TeXJob` constructed with the input path, device, and options ([TeXJob](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/), [TeXOptions](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/)). A minimal input can use the standard `article` class and a document body; external packages, fonts, or files must be supported and supplied as needed. A valid Aspose.TeX license is needed for production use.

## latex-to-image-05

How to convert LaTeX to SVG?

Origin: copilot-cli. Compilation: no_code.

Use [ObjectLaTeX](https://reference.aspose.com/tex/cpp/aspose.tex/texconfig/get_objectlatex/) with `SvgSaveOptions`, an output working directory, and a [`TeXJob`](https://reference.aspose.com/tex/cpp/aspose.tex/texjob/texjob/) using [`SvgDevice`](https://reference.aspose.com/tex/cpp/aspose.tex.presentation.svg/svgdevice/svgdevice/).

I can’t provide the requested standalone program reliably: the available documentation does not identify the SVG headers, and access to the installed SDK headers was denied. The MCP reference also resolves to latest-stable rather than confirming version 26.11.0.

## tex-options-04

How to ignore missing packages?

Origin: copilot-cli. Compilation: passed.

Set `TeXOptions::set_IgnoreMissingPackages(true)` before creating the job. It tells the engine to continue when it cannot read a requested package; it does **not** provide that package’s commands, so the document may still fail if it uses them. The program below creates a sample `.tex` file that requests an absent package but doesn’t use its features.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h"
#include "system/smart_ptr.h"

int main()
{
    namespace fs = std::filesystem;

    const fs::path inputDir = "tex-input";
    const fs::path outputDir = "tex-output";
    fs::create_directories(inputDir);
    fs::create_directories(outputDir);

    const fs::path inputFile = inputDir / "ignore-missing.tex";
    std::ofstream tex(inputFile, std::ios::binary);
    if (!tex)
    {
        std::cerr << "Could not create the sample TeX file.\n";
        return 1;
    }

    tex << R"(\documentclass{article}
\usepackage{package-not-installed}
\begin{document}
This document does not use commands from the missing package.
\end{document}
)";
    tex.close();
    if (!tex)
    {
        std::cerr << "Could not write the sample TeX file.\n";
        return 1;
    }

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_IgnoreMissingPackages(true);
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(u"tex-output"));
    options->set_SaveOptions(
        System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfSaveOptions>());

    auto device = System::MakeObject<Aspose::TeX::Presentation::Pdf::PdfDevice>();
    auto job = System::MakeObject<Aspose::TeX::TeXJob>(
        u"tex-input\\ignore-missing.tex", device, options);
    job->Run();

    return 0;
}
```

If the document needs the package, provide its package files through [`set_RequiredInputDirectory`](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_requiredinputdirectory/) instead; Aspose.TeX’s [input-options guidance](https://docs.aspose.com/tex/cpp/latex-to-image/) describes supplying dependencies there. The ignore flag’s documented behavior is to ignore a missing-package read attempt ([API reference](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_ignoremissingpackages/)). This uses the requested Aspose.TeX for C++ 26.11.0 API; the sample needs no external service or credentials.

## tex-options-05

How to avoid building ligatures?

Origin: copilot-cli. Compilation: passed.

Set [`TeXOptions::set_NoLigatures(true)`](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_noligatures/) before running the job. It cancels ligatures in all fonts.

This example creates a sample LaTeX document and produces a PDF using the [PDF conversion workflow](https://docs.aspose.com/tex/cpp/latex-to-pdf/). It refuses to overwrite an existing `ligature-demo` directory.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "system/smart_ptr.h"

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    if (!fs::create_directory("ligature-demo")) {
        std::cerr << "ligature-demo already exists; choose a fresh directory.\n";
        return 1;
    }

    std::ofstream input("ligature-demo\\sample.tex");
    input << R"(\documentclass{article}
\begin{document}
office affinity fluffy
\end{document}
)";
    input.close();
    if (!input) {
        std::cerr << "Could not write the sample input.\n";
        return 1;
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_NoLigatures(true);
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"ligature-demo"));
    options->set_SaveOptions(System::MakeObject<PdfSaveOptions>());

    auto job = System::MakeObject<TeXJob>(
        u"ligature-demo\\sample.tex", System::MakeObject<PdfDevice>(), options);
    const int result = static_cast<int>(job->Run());
    std::cout << "TeX job result: " << result << "; see the log for details.\n";
    return result;
}
```

The sample uses basic LaTeX and its default fonts; no external packages or services are needed. An unlicensed installation has [evaluation limitations](https://docs.aspose.com/tex/cpp/faq/). The MCP reference resolves to latest-stable rather than a separately identified 26.11.0 reference.

## tex-options-06

How to repeat the job?

Origin: copilot-cli. Compilation: passed.

Set [`TeXOptions::set_Repeat(true)`](https://reference.aspose.com/tex/cpp/aspose.tex/texoptions/set_repeat/) before `Run()`. It runs the job twice, allowing the second pass to use auxiliary data such as cross-references.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Xps/XpsDevice.h"
#include "system/smart_ptr.h"

int main()
{
    std::filesystem::create_directories("repeat-output");

    std::ofstream input("repeat-example.tex", std::ios::trunc);
    input << R"(\documentclass{article}
\begin{document}
See section~\ref{sec:example}.
\section{Example}\label{sec:example}
A repeated job resolves the reference.
\end{document}
)";
    input.close();
    if (!input) {
        std::cerr << "Could not write repeat-example.tex\n";
        return 1;
    }

    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::get_ObjectLaTeX());
    options->set_OutputWorkingDirectory(
        System::MakeObject<Aspose::TeX::IO::OutputFileSystemDirectory>(
            u".\\repeat-output"));
    options->set_Repeat(true);

    auto job = System::MakeObject<Aspose::TeX::TeXJob>(
        u"repeat-example.tex",
        System::MakeObject<Aspose::TeX::Presentation::Xps::XpsDevice>(),
        options);
    const auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the terminal and transcript for diagnostics.\n";
}
```

The example overwrites `repeat-example.tex` and may overwrite files in `repeat-output`. It uses the SDK’s basic LaTeX support and default XPS output; no external service is needed. Without a license, [evaluation limits](https://docs.aspose.com/tex/cpp/licensing/) apply. The documentation lookup resolved to latest stable rather than confirming 26.11.0 specifically.

## tex-options-08

How to turn graphics to raster images?

Origin: copilot-cli. Compilation: passed.

Set [`set_RasterizeIncludedGraphics(true)`](https://reference.aspose.com/tex/cpp/aspose.tex.presentation/saveoptions/set_rasterizeincludedgraphics/) to rasterize included PS/EPS or XPS/OXPS graphics during typesetting. This example writes a **PDF containing rasterized graphics**, not separate image files.

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include <Aspose.TeX.Cpp/IO/InputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h>
#include <Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
#include <Aspose.TeX.Cpp/TeXJob.h>
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <system/smart_ptr.h>

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    const fs::path root = "raster-graphics-example";
    if (!fs::create_directory(root))
    {
        std::cerr << "The example directory already exists; refusing to overwrite it.\n";
        return 1;
    }
    fs::create_directory(root / "input");
    fs::create_directory(root / "output");

    {
        std::ofstream eps(root / "input" / "graphic.eps", std::ios::binary);
        eps.exceptions(std::ios::failbit | std::ios::badbit);
        eps << "%!PS-Adobe-3.0 EPSF-3.0\n"
               "%%BoundingBox: 0 0 100 100\n"
               "0 0.3 0.8 setrgbcolor\n"
               "10 10 moveto 90 10 lineto 50 90 lineto closepath fill\n"
               "%%EOF\n";
        eps.close();

        std::ofstream tex(root / "input" / "sample.tex", std::ios::binary);
        tex.exceptions(std::ios::failbit | std::ios::badbit);
        tex << "\\documentclass{article}\n"
               "\\usepackage{graphicx}\n"
               "\\begin{document}\n"
               "Included graphic: \\includegraphics{graphic.eps}\n"
               "\\end{document}\n";
        tex.close();
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_InputWorkingDirectory(
        System::MakeObject<InputFileSystemDirectory>(
            u"raster-graphics-example\\input"));
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(
            u"raster-graphics-example\\output"));

    auto saveOptions = System::MakeObject<PdfSaveOptions>();
    saveOptions->set_RasterizeIncludedGraphics(true);
    options->set_SaveOptions(saveOptions);

    auto job = System::MakeObject<TeXJob>(
        u"raster-graphics-example\\input\\sample.tex",
        System::MakeObject<PdfDevice>(), options);
    const auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the output log for diagnostics.\n";
    return static_cast<int>(result);
}
```

The program creates its own `.tex` and EPS inputs and refuses to reuse an existing example directory. It targets `output\sample.pdf`; see the [LaTeX-to-PDF guide](https://docs.aspose.com/tex/cpp/latex-to-pdf/) for input directories and package dependencies. The basic LaTeX system and graphics package are included; other documents may require additional packages or fonts. An unlicensed installation has [evaluation limitations](https://docs.aspose.com/tex/cpp/faq/).

## tex-options-09

How to subset fonts?

Origin: copilot-cli. Compilation: passed.

Set [`SubsetFonts`](https://reference.aspose.com/tex/cpp/aspose.tex.presentation/saveoptions/set_subsetfonts/) on PDF save options before running the [LaTeX-to-PDF job](https://docs.aspose.com/tex/cpp/latex-to-pdf/):

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Aspose.TeX.Cpp/IO/OutputFileSystemDirectory.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfDevice.h"
#include "Aspose.TeX.Cpp/Presentation/Pdf/PdfSaveOptions.h"
#include "Aspose.TeX.Cpp/TeXConfig.h"
#include "Aspose.TeX.Cpp/TeXJob.h"
#include "Aspose.TeX.Cpp/TeXOptions.h"
#include "system/smart_ptr.h"

int main()
{
    namespace fs = std::filesystem;
    using namespace Aspose::TeX;
    using namespace Aspose::TeX::IO;
    using namespace Aspose::TeX::Presentation::Pdf;

    if (!fs::create_directory("font-subset-output"))
    {
        std::cerr << "font-subset-output already exists; refusing to overwrite it.\n";
        return 1;
    }

    std::ofstream input("font-subset-output\\sample.tex");
    input << "\\documentclass{article}\n"
             "\\begin{document}\n"
             "Hello, font subsetting!\n"
             "\\end{document}\n";
    input.close();
    if (!input)
    {
        std::cerr << "Could not write sample.tex.\n";
        return 1;
    }

    auto options = TeXOptions::ConsoleAppOptions(TeXConfig::get_ObjectLaTeX());
    options->set_OutputWorkingDirectory(
        System::MakeObject<OutputFileSystemDirectory>(u"font-subset-output"));

    auto pdfOptions = System::MakeObject<PdfSaveOptions>();
    pdfOptions->set_SubsetFonts(true);
    options->set_SaveOptions(pdfOptions);

    auto job = System::MakeObject<TeXJob>(
        u"font-subset-output\\sample.tex",
        System::MakeObject<PdfDevice>(),
        options);
    const auto result = job->Run();
    std::cout << "TeX job result: " << static_cast<int>(result)
              << ". Check the output transcript for details.\n";
}
```

The program creates its input and writes `font-subset-output\sample.pdf`; it refuses to reuse that directory. It uses basic LaTeX without external packages. Without a license, [evaluation limitations](https://docs.aspose.com/tex/cpp/licensing/) apply. The MCP reference resolved to **latest-stable**, so its exact correspondence to 26.11.0 could not be confirmed.

## latex-repair-01

How to check and repair a LaTeX file?

Origin: copilot-cli. Compilation: no_code.

Use [`LaTeXRepairer`](https://reference.aspose.com/tex/cpp/aspose.tex.features/latexrepairer/) with [`LaTeXRepairerOptions`](https://reference.aspose.com/tex/cpp/aspose.tex.features/latexrepaireroptions/) and call [`Run()`](https://reference.aspose.com/tex/cpp/aspose.tex.features/latexrepairer/run/), which performs repair and check jobs and returns a job result. Keep a backup and review the repaired file; automatic repair may not preserve the intended meaning.

Set separate input and output working directories. Supply missing packages through the [required input directory](https://reference.aspose.com/tex/cpp/aspose.tex.features/latexrepaireroptions/set_requiredinputdirectory/); arbitrary packages and fonts should not be assumed available.

I can’t provide the requested standalone program reliably: the documentation lookup did not identify the repairer’s SDK-relative headers, and access to the installed SDK was denied. The lookup also did not establish the output filenames or enum values for version 26.11.0.
