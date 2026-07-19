#pragma once
#include <string>
#include <random>

class NameGenerator {

    public:
    NameGenerator(unsigned int seed);
    std::string RandomHumanName();
    std::string RandomHomunculusName();


    private:
    std::mt19937 engine;
    void AppendNamePart(std::string& name, const std::string& nextPart);
    bool IsVowel(char character) const;
    bool RequiresVowelBridge(const std::string& beginning, const std::string& ending) const;
};