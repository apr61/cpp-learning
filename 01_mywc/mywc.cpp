
#include <iostream>
#include <fstream>
#include <string>

void perform_wc(std::string & option, std::string & file)
{
    std::ifstream ifs(file);

    if(!ifs)
    {
        std::cerr << "Unable to open file '" << file << "' in read mode" << std::endl;
    }
    else
    {
        std::string line;
        size_t line_count = 0;
        size_t word_count = 0;
        size_t bytes_count = 0;

        while(std::getline(ifs, line))
        {
            bool in_word = false;
            for(char ch : line)
            {
                if(std::isspace(static_cast<unsigned char>(ch)))
                {
                    in_word = false;
                }
                else if(!in_word)
                {
                    word_count++;
                    in_word = true;
                }
            }

            bytes_count += line.size() + 1;
            line_count++;
        }

        if(option == "all")
        {
            std::cout << line_count << "\t" << word_count << "\t" << bytes_count << "\t" << file << std::endl;
        } 
        else if(option == "-l" || option == "--lines")
        {
            std::cout << line_count << "\t" << file << std::endl;
        }
        else if(option == "-w" || option == "--words")
        {
            std::cout << word_count << "\t" << file << std::endl;
        }
        else if(option == "-c" || option == "--bytes")
        {
            std::cout << bytes_count << "\t" << file << std::endl;
        }
    }
}

void print_help()
{
    std::cout << "USAGE : mywc [OPTION]... [FILE].." << std::endl;
    std::cout << "OPTIONS" << std::endl;
    std::cout << "\t-l, --lines\t\tPrint the number of lines" << std::endl;
    std::cout << "\t-c, --bytes\t\tPrint the number of bytes" << std::endl;
    std::cout << "\t-w, --words\t\tPrint the number of words" << std::endl;
    std::cout << "\t--help\t\tPrint help and exit" << std::endl;
}

int main(int argc, char ** argv)
{
    if(argc == 1)
    {
        std::cerr << "Received invalid arguments" << std::endl;
        std::cout << "use --help for help" << std::endl;
        return -1;
    }

    std::string option = "";
    std::string file = "";
    bool got_option = false;

    for(int i = 1; i < argc; i++)
    {
        std::string value = argv[i];
        if(value == "-l" || value == "--lines" || value == "-c" || value == "--bytes" || value == "-w" || value == "--words")
        {
            option = value;
            got_option = true;
        }
        else if(value == "--help")
        {
            print_help();
            return 1;
        }
        else if(got_option)
        {
            file = value;
        }
    }

    if(argc == 2 && !got_option)
    {
        // print all options, lines, words, bytes
        file = argv[1];
        option = "all";
    }

    if(file.empty())
    {
        std::cerr << "Received invalid file" << std::endl;
        return -1;
    }

    perform_wc(option, file);
    
    return 0;
}