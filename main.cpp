#include <iostream>
#include <fstream>
#include <exception>
#include "TextProcess.h"

using namespace std;

void showHelp() {
    cout<<"Usage:"<<endl;
    cout<<"RainMachine <cmd> <file> <opts>"<<endl;
    cout<<endl;
    cout<<"General options:"<<endl;
    cout<<"\t--help,-h    Show this help"<<endl;
    cout<<"\t-verbose     Show original lines"<<endl;
    cout<<endl;
    cout<<"Valid commands:"<<endl;
    cout<<"\tcalibration"<<endl;
    cout<<"\tmap"<<endl;
    cout<<endl;
    cout<<"Valid options:"<<endl;
    cout<<"\tFor calibration:"<<endl;
    cout<<"\t\t-zero     Allows zero digit (0,zero)"<<endl;
    cout<<"\t\t-overlap  Allows any kind of overlap (e.g. 1 => 11, twone => 21)"<<endl;
    cout<<"\tFor map:"<<endl;
    cout<<"\t\t-overlap  A symbol between two coordinates validates both (e.g. \".4157%1114..\")"<<endl;
    cout<<"\t\t-overflow Allow a coordinate to contain minute value higher than 59 (e.g. 45° 66' = 46° 6')"<<endl;
}

int main(int argc, char* argv[])
{
    if (argc == 1) {
        showHelp();
        return EXIT_FAILURE;
    }

    const string_view cmd{argv[1]};

    if (cmd == "--help" || cmd == "-h") {
        showHelp();
        return EXIT_SUCCESS;
    }

    if (cmd != "calibration" && cmd != "map") {
        cerr << "Unknown command: " << cmd << '\n';
        return EXIT_FAILURE;
    }

    if (argc < 3) {
        cerr << "Missing input file.\n";
        return EXIT_FAILURE;
    }

    const char* filename = argv[2];

    bool bAllowOverlap = false;
    bool bAllowOverflow = false;
    bool bAcceptZero = false;
    bool bVerbose = false;

    // Parse command-specific options.
    for (int i = 3; i < argc; ++i) {
        const string_view opt{argv[i]};

        if (opt == "-overlap") {
            bAllowOverlap = true;
        }
        else if (opt == "-overflow" && cmd == "map") {
            bAllowOverflow = true;
        }
        else if (opt == "-verbose") {
            bVerbose = true;
        }
        else if (opt == "-zero" && cmd == "calibration") {
            bAcceptZero = true;
        }
        else {
            cerr << "Invalid option for command '" << cmd
                 << "': " << opt << '\n';
            return EXIT_FAILURE;
        }
    }

    // Open the input file.
    ifstream is(filename);

    if (!is) {
        cerr << "Failed to open input file: " << filename << '\n';
        return EXIT_FAILURE;
    }

    // Dispatch the selected command.
    RainMachine::TextProcess processor(bVerbose);

    try{
        if (cmd == "calibration") {
            processor.calibration(is, bAllowOverlap, bAcceptZero);
        }
        else if (cmd == "map") {
            processor.map_locate(is, bAllowOverlap, bAllowOverflow);
        }
    }catch(std::exception& ex){
        std::cerr<<ex.what()<<std::endl;
        return EXIT_FAILURE;
    }catch(...) {
        std::cerr<<"Unhandled exception"<<std::endl;
        return EXIT_FAILURE;
    }

    // Check for input stream errors.
    if (is.bad() || (is.fail() && !is.eof())) {
        cerr << "Error while reading input file: " << filename << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
