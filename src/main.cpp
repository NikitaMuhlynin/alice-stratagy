#include <fstream>
#include <string>
#include <utility>

#include "AliceStrategy.h"
#include "BotContext.h"
#include "DungeonParser.h"
#include "InputError.h"

int main(int argc, char* argv[]) {
    std::string inputFileName = "in.txt";

    if (argc >= 2) {
        inputFileName = argv[1];
    }

    std::ofstream output("result.txt");

    try {
        DungeonParser parser;
        Dungeon dungeon = parser.parseFile(inputFileName);

        BotContext bot(std::move(dungeon), output);
        AliceStrategy strategy;

        strategy.run(bot);
        bot.printResult();
    } catch (const InputError& error) {
        output << error.line() << '\n';
    } catch (...) {
        output << "Unkown error" << '\n';
    }

    return 0;
}