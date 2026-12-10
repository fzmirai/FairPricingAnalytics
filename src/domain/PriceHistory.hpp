#pragma once

#include <string>
#include <vector>

struct PriceHistory
{
    std::string service_name;

    std::vector<double> years;
    std::vector<double> prices;
};
