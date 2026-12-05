// SDK configuration smoke test. This does not typeset a document.
#include <Aspose.TeX.Cpp/TeXOptions.h>
#include <Aspose.TeX.Cpp/TeXConfig.h>
int main()
{
    auto options = Aspose::TeX::TeXOptions::ConsoleAppOptions(
        Aspose::TeX::TeXConfig::ObjectTeX());
    return options ? 0 : 1;
}
