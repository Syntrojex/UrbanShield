#include "CityGrid.h"
#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "USAGE: citygrid <junctions file> <incidents file> <roads file> <script file>\n";
        return 1;
    }
    const char* names[4] = {argv[1], argv[2], argv[3], argv[4]};
    for (int i = 0; i < 4; ++i) {
        ifstream file(names[i]);
        if (!file) {
            cout << "FATAL: cannot open " << names[i] << "\n";
            return 1;
        }
    }
    CityGrid app;
    app.run(argv[1], argv[2], argv[3], argv[4]);
    return 0;
}
