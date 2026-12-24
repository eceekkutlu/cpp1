#include <exception>
#include <fstream>
#include <iostream>
#include <string>

static int error(const std::string &message)
{
    std::cout << "Error: " << message << std::endl;
    return 1;
}

static bool readFile(std::ifstream &input, std::string &content)
{
    char buffer[4096];

    while (input.read(buffer, sizeof(buffer)) || input.gcount() > 0)
        content.append(buffer, static_cast<std::string::size_type>(input.gcount()));
    return input.eof() && !input.bad();
}

static void writeReplacements(std::ofstream &output,
    const std::string &content, const std::string &s1, const std::string &s2)
{
    std::string::size_type start = 0;
    std::string::size_type match = content.find(s1, start);

    while (match != std::string::npos)
    {
        output << content.substr(start, match - start) << s2;
        start = match + s1.size();
        match = content.find(s1, start);
    }
    output << content.substr(start);
}

static int replaceFile(const std::string &filename,
    const std::string &s1, const std::string &s2)
{
    if (s1.empty())
        return error("s1 must not be empty.");

    std::ifstream input(filename.c_str(), std::ios::binary);
    if (!input)
        return error("Could not open the input file.");

    std::string content;
    if (!readFile(input, content))
        return error("Could not read the input file.");
    input.close();

    const std::string outputName = filename + ".replace";
    std::ofstream output(outputName.c_str(), std::ios::binary);
    if (!output)
        return error("Could not open the output file.");

    writeReplacements(output, content, s1, s2);
    output.close();
    if (!output)
        return error("Could not write the output file.");
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 4)
        return error("Usage: ./replace <filename> <s1> <s2>");

    try
    {
        return replaceFile(argv[1], argv[2], argv[3]);
    }
    catch (const std::exception &exception)
    {
        std::cout << "Error: " << exception.what() << std::endl;
        return 1;
    }
}
