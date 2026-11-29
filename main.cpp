#include <iostream>

using namespace std;

void showHelp() {
    cout<<"Usage:"<<endl;
    cout<<"RainMachine <cmd> <file> <opts>"<<endl;
    cout<<endl;
    cout<<"Valid commands:"<<endl;
    cout<<"\tcalibration"<<endl;
    cout<<"\tmap"<<endl;
    cout<<endl;
    cout<<"Valid options:"<<endl;
    cout<<"\tFor calibration:"<<endl;
    cout<<"\t\t-zero     Allows zero digit (0,zero)"<<endl;
    cout<<"\t\t-overlap  Allows any kind of overlap (eg. 1 => 11, twone => 21)"<<endl;
    cout<<"\tFor map:"<<endl;
    cout<<"\t\tTBD"<<endl;
}

int main()
{
    showHelp();
    return 0;
}
