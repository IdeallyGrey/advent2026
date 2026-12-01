#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

std::vector<int> input;

int main(int argc, char **argv)
{


    std::ifstream f("input.txt");

    if (!f.is_open()){
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::string s;

    // Read each line from the file
    while (std::getline(f, s)) {
        input.push_back(std::stoi(s));
    }

    // Close the file
    f.close();




    std::vector<int> tally(*std::max_element(input.begin(), input.end()) + 1, 0);

    for (auto i : input) {
        tally[i]++;
    }


    // Part 1 scan
    std::vector<int> maxes(3,0);

    for (int j = 0; j < maxes.size(); j++) {
        // Iterator-to-index line from https://stackoverflow.com/a/58767978/15872423
        maxes[j] = std::distance(tally.begin(), std::max_element(tally.begin(), tally.end()));
        *std::max_element(tally.begin(), tally.end()) = 0;
    }


    // Part 2 scan
    for (int i = 0; i < tally.size(); i++) {
        if (tally[i] == 0) {
            tally[i] = *std::max_element(tally.begin(), tally.end());
        }
    }

    std::vector<int> mins(3,0);

    for (int j = 0; j < mins.size(); j++) {
        // Iterator-to-index line from https://stackoverflow.com/a/58767978/15872423
        mins[j] = std::distance(tally.begin(), std::min_element(tally.begin(), tally.end()));
        *std::min_element(tally.begin(), tally.end()) = *std::max_element(tally.begin(), tally.end());
    }





    std::cout << "Output part 1: " << maxes[0] << "*" << maxes[1] << "*" << maxes[2] << " = "<< maxes[0] * maxes[1] * maxes[2] << std::endl;
    std::cout << "Output part 2: " << mins[0] << "*" << mins[1] << "*" << mins[2] << " = " << mins[0] * mins[1] * mins[2] << std::endl;

    return 0;
}
