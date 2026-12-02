#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

void part1(std::string program);

int main(int argc, char **argv) {

    std::string program;

    std::ifstream f("input.txt");
    if (!f.is_open()){
        std::cerr << "Error opening the file!";
        exit(EXIT_FAILURE);
    }
    std::getline(f, program);
    f.close();



    std::cout << "Part 1:" << std::endl;
    part1(program);



    // part 2 transformation
    // roygbv -> rvbgyo
    std::vector<std::string> color = {"r", "v", "b", "g", "y", "o"};
    std::vector<int> tally(6,0);

    for (auto &instruction : program) {
        switch(instruction) {
            case 'r':
                tally[0]++;
                break;
            case 'v':
                tally[1]++;
                break;
            case 'b':
                tally[2]++;
                break;
            case 'g':
                tally[3]++;
                break;
            case 'y':
                tally[4]++;
                break;
            case 'o':
                tally[5]++;
                break;
            default:
                std::cout << "Invalid" << std::endl;
                break;
        }
    }

    program = "";

    for (int i : {0, 1, 2, 3, 4, 5}) {
        while (tally[i] > 0) {
            program.append(color[i]);
            tally[i]--;
        }
    }


    std::cout << "Part 2:" << std::endl;
    part1(program);

}

void move(int &current, int &distance) {
    current++;
    if (current > 5) {
        current = 0;
    }
    distance++;
}

void part1(std::string program) {
    int distance = 0;
    int current = 0;

    std::vector<char> color = {'r', 'o', 'y', 'g', 'b', 'v'}; // Map colors to int values, cycle a counter? roygbv = 012345

    // program = "roygbv";

    for (auto &instruction : program) {
        move(current, distance);
        while (instruction != color[current]) {
            move(current, distance);
        }
    }

    std::cout << "Distance travelled: " << distance << std::endl;
}
