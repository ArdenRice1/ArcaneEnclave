#include "NameGenerator.h"
#include <vector>

NameGenerator::NameGenerator(unsigned int seed)
    : engine(seed)
{
}

std::string NameGenerator::RandomHumanName()
{
    std::vector<std::string> beginnings = {
        "Kael",
        "Mor",
        "El",
        "Thar",
        "Bren",
        "Luc",
        "Thor",
        "Ar"};

    std::vector<std::string> middles = {
        "an",
        "or",
        "el",
        "ia",
        "ar",
        "en"};

    std::vector<std::string> endings = {
        "th",
        "ius",
        "a",
        "on",
        "as",
        "er",
        "ag"};

    std::uniform_int_distribution<std::size_t> beginningIndexDistribution(
        0,
        beginnings.size() - 1);

    std::uniform_int_distribution<std::size_t> middleIndexDistribution(
        0,
        middles.size() - 1);

    std::uniform_int_distribution<std::size_t> endIndexDistribution(
        0,
        endings.size() - 1);

    std::size_t beginningIndex = beginningIndexDistribution(engine);
    std::size_t endIndex = endIndexDistribution(engine);
    std::string name = beginnings[beginningIndex];

    std::bernoulli_distribution patternDistribution(0.5);
    bool useMiddle = patternDistribution(engine);
    if (useMiddle)
    {
        std::size_t middleIndex = middleIndexDistribution(engine);
        AppendNamePart(name, middles[middleIndex]);
    }
    AppendNamePart(name, endings[endIndex]);
    return name;
}

std::string NameGenerator::RandomHomunculusName()
{
    std::vector<std::string> beginnings = {
        "Xor",
        "Vek",
        "Dral",
        "Zun",
        "Kry",
        "Lom",
        "Nhar",
        "Grev"};

    std::vector<std::string> vowelBridges = {
        "a",
        "e",
        "i",
        "o",
        "u"};

    std::vector<std::string> endings = {
        "gr",
        "th",
        "sk",
        "mn",
        "zz",
        "rk",
        "k",
        "m"};

    std::uniform_int_distribution<std::size_t> beginningIndexDistribution(
        0,
        beginnings.size() - 1);

    std::uniform_int_distribution<std::size_t> vowelIndexDistribution(
        0,
        vowelBridges.size() - 1);

    std::uniform_int_distribution<std::size_t> endIndexDistribution(
        0,
        endings.size() - 1);

    std::size_t beginningIndex = beginningIndexDistribution(engine);
    std::size_t endIndex = endIndexDistribution(engine);
    std::string name = beginnings[beginningIndex];

    std::bernoulli_distribution patternDistribution(0.5);
    bool useVowelBridges = patternDistribution(engine) ||
        RequiresVowelBridge(
                beginnings[beginningIndex],
                endings[endIndex]
        );
        
    if (useVowelBridges)
    {
        std::size_t vowelIndex = vowelIndexDistribution(engine);
        AppendNamePart(name, vowelBridges[vowelIndex]);
    }
    AppendNamePart(name, endings[endIndex]);
    return name;
}

void NameGenerator::AppendNamePart(
    std::string &name,
    const std::string &nextPart)
{
    if (!name.empty() &&
        !nextPart.empty() &&
        name.back() == nextPart.front() &&
        IsVowel(name.back()))
    {
        name.pop_back();
    }
    name += nextPart;
}

bool NameGenerator::IsVowel(char character) const
{
    return character == 'a' ||
           character == 'e' ||
           character == 'i' ||
           character == 'o' ||
           character == 'u';
}

bool NameGenerator::RequiresVowelBridge(const std::string& beginning, const std::string& ending) const
{
    if (beginning.empty() || ending.empty()) {
        return false;
        }
    return  ending == "mn" ||
            ending == "gr" ||
            (beginning.back() == 'n' && ending == "m") ||
            (beginning.back() == 'm' && ending == "rk");

}
