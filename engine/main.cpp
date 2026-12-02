#include "CityGrid.h"
#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "USAGE: citygrid <junctions file> <incidents file> <script file>\n";
        return 1;
    }
    const char* names[3] = {argv[1], argv[2], argv[3]};
    for (int i = 0; i < 3; ++i) {
        ifstream f(names[i]);
        if (!f) {
            cout << "FATAL: cannot open " << names[i] << "\n";
            return 1;
        }
    }
    CityGrid app;
    app.run(argv[1], argv[2], argv[3]);
    return 0;
}
